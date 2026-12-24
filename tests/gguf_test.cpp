// The GGUF path of the host: probe, configuration, weights and the CPU
// reference, on a random model. With MUSE_GLIMMER_GGUF set (and
// MUSE_GLIMMER_MODEL for the INT4 directory), also a released file.
#include <array>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <gufo/ext/gguf_reader.hpp>
#include <vector>

#include "check.hpp"
#include "config.hpp"
#include "draft_weights.hpp"
#include "probe.hpp"
#include "reference.hpp"
#include "tiny_gguf.hpp"
#include "tokenizer.hpp"
#include "vision/weights.hpp"
#include "weights.hpp"

using namespace gufo::models::muse_glimmer;
using gufo::core::GgmlType;

namespace {

constexpr std::array kTypes{
    GgmlType::kQ4_K, GgmlType::kQ6_K, GgmlType::kIQ4_XS, GgmlType::kQ5_K,
    GgmlType::kQ8_0, GgmlType::kQ4_0, GgmlType::kIQ4_NL, GgmlType::kIQ3_S,
    GgmlType::kF16,  GgmlType::kBF16, GgmlType::kF32};

void TestTiny() {
  const test::TinyGguf files(kTypes);
  CHECK(ProbeMuseGlimmer(files.file.string()));
  std::string error;
  const auto model = ModelWeights::Open(files.file, &error);
  if (!model)
    std::fprintf(stderr, "%s\n", error.c_str());
  CHECK(model && model->IsGguf());
  const Config& c = model->config;
  CHECK(c.num_layers == 4 && c.QDim() == 4096 && c.KvDim() == 256);
  CHECK(c.sliding_window == 3 && c.IsSliding(2) && !c.IsSliding(3));
  CHECK(c.rope_theta[0] == 500000.0F && c.rope_theta[3] == 0.0F);
  CHECK(c.qk_scale == 1.0F && c.interleaved_rope && !c.qat_rounding);
  CHECK(c.output_multiplier == 0.2F && c.final_logit_softcap == 20.0F);
  // The files' gains already hold the implicit 1 and the query scale.
  CHECK(model->layers[0].attn_norm[0] >= 1.5F);
  CHECK(model->layers[0].q_norm[0] >= 3.87F &&
        model->layers[0].k_norm[0] >= 1.0F);
  CHECK(model->layers[0].ggml.q.rows == 4096 &&
        model->layers[0].ggml.o.cols == 4096);

  // No row sees later tokens, and the window is long enough to matter.
  const std::vector<std::int32_t> tokens{1, 5, 3, 3, 9, 15, 0, 2};
  const ReferenceOptions options{};  // the rounding does not apply
  const auto all = ReferenceLogits(*model, tokens, options);
  const auto prefix =
      ReferenceLogits(*model, std::span(tokens).first(5), options);
  CHECK(all.size() == tokens.size() * 16);
  for (std::size_t i = 0; i < prefix.size(); ++i) {
    CHECK(std::isfinite(all[i]) && std::fabs(all[i]) <= 20.0F);
    CHECK(std::fabs(all[i] - prefix[i]) < 1e-5F);
  }
  // Another model gives other logits.
  const test::TinyGguf other(kTypes, 99);
  const auto again = ModelWeights::Open(other.file, &error);
  CHECK(again);
  const auto different = ReferenceLogits(*again, tokens, options);
  double distance = 0.0;
  for (std::size_t i = 0; i < all.size(); ++i)
    distance += std::fabs(all[i] - different[i]);
  CHECK(distance > 1.0);
}

void TestRejects() {
  std::string error;
  // Q2_K is a GGML type the kernels do not read.
  const std::array unsupported{GgmlType::kQ2_K};
  const test::TinyGguf files(unsupported);
  CHECK(!ModelWeights::Open(files.file, &error));
  CHECK(error.find("not supported") != std::string::npos);
  CHECK(!ProbeMuseGlimmer((files.path / "nothing.gguf").string()));
  CHECK(!ProbeMuseGlimmer(files.path.string()));
}

void TestDrafterLayers() {
  std::string error;
  const auto target = Config::Parse(test::kTinyConfig, &error);
  CHECK(target);
  const test::TinyDraft draft;
  for (const std::uint32_t layers : {kMaxDraftLayers, kMaxDraftLayers + 1}) {
    const bool fits = layers == kMaxDraftLayers;
    const test::TinyDraftGguf files(draft, layers);
    const auto reader = gufo::core::GgufReader::OpenFile(files.file, &error);
    CHECK(reader);
    CHECK(DraftConfig::FromGguf(*reader, *target, &error).has_value() == fits);
    CHECK(fits || error.find("too many layers") != std::string::npos);

    std::string text = test::kTinyDraftConfig;
    const auto replace = [&](const std::string& from, const std::string& to) {
      const auto at = text.find(from);
      CHECK(at != std::string::npos);
      text.replace(at, from.size(), to);
    };
    replace("\"num_hidden_layers\": 2",
            "\"num_hidden_layers\": " + std::to_string(layers));
    std::string types = "\"sliding_attention\"";
    for (std::uint32_t i = 1; i < layers; ++i)
      types += ", \"sliding_attention\"";
    replace("\"sliding_attention\", \"sliding_attention\"", types);
    CHECK(DraftConfig::Parse(text, *target, &error).has_value() == fits);
    CHECK(fits || error.find("too many layers") != std::string::npos);
  }
}

void TestMmproj() {
  std::string error;
  const test::TinyMmproj good;
  const auto weights = vision::VisionWeights::Open(good.file, &error);
  if (!weights)
    std::fprintf(stderr, "%s\n", error.c_str());
  CHECK(weights && weights->config.HeadDim() == 96);
  // Queries and keys are stored as rows 0, 48, 1, 49 ... of each head.
  const auto& layer = weights->layers[0];
  std::vector<float> row(192);
  for (const auto* linear : {&layer.q, &layer.k, &layer.v, &layer.o}) {
    const bool rotated = linear == &layer.q || linear == &layer.k;
    for (std::uint32_t head = 0; head < 2; ++head) {
      for (std::uint32_t i = 0; i < 48; ++i) {
        for (std::uint32_t half = 0; half < 2; ++half) {
          const std::uint32_t at = 96 * head + 48 * half + i;
          const auto stored = float(rotated ? 96 * head + 2 * i + half : at);
          DecodeRow(linear->weight, at, row.data());
          CHECK(row[0] == stored && row[191] == stored);
          CHECK(linear->bias[at] == stored);
        }
      }
    }
  }
  // I32 has the size of FP32, but is not decoded.
  for (const char* tensor :
       {"v.blk.0.attn_q.weight", "v.blk.0.ffn_down.weight", "mm.2.weight"}) {
    const test::TinyMmproj bad(tensor, GgmlType::kI32);
    CHECK(!vision::VisionWeights::Open(bad.file, &error));
    CHECK(error.find(tensor) != std::string::npos);
    CHECK(error.find("unsupported type") != std::string::npos);
  }
}

void TestReleased() {
  const char* file = std::getenv("MUSE_GLIMMER_GGUF");
  if (file == nullptr)
    return;
  CHECK(ProbeMuseGlimmer(file));
  std::string error;
  const auto model = ModelWeights::Open(file, &error);
  if (!model)
    std::fprintf(stderr, "%s\n", error.c_str());
  CHECK(model && model->config.num_layers == 52);
  CHECK(model->config.hidden_size == 6656 &&
        model->config.vocab_size == 202048);
  CHECK(model->config.sliding_window == 2048);
  CHECK(model->layers[3].q_norm.size() == 128);

  const auto reader = gufo::core::GgufReader::OpenFile(file, &error);
  CHECK(reader);
  const auto gguf_tokenizer = Tokenizer::FromGguf(*reader, &error);
  if (!gguf_tokenizer)
    std::fprintf(stderr, "%s\n", error.c_str());
  CHECK(gguf_tokenizer && gguf_tokenizer->size() == 202048);
  const char* directory = std::getenv("MUSE_GLIMMER_MODEL");
  if (directory == nullptr)
    return;
  const auto json_tokenizer = Tokenizer::FromDirectory(directory, &error);
  CHECK(json_tokenizer && json_tokenizer->size() == gguf_tokenizer->size());
  for (TokenId id = 0; id < gguf_tokenizer->size(); ++id)
    CHECK(gguf_tokenizer->Bytes(id) == json_tokenizer->Bytes(id));
  for (const char* text :
       {"Hello, world!", "  indented\n\n\tcode(x) { return 3.14159; }",
        "<|start|>user<|message|>Bonjour le monde<|eom|>",
        "日本語のテキスト and emoji 🙂🙂", "1234567890 12345 1 22 333 4444"}) {
    CHECK(gguf_tokenizer->Encode(text) == json_tokenizer->Encode(text));
    CHECK(gguf_tokenizer->Encode(text, false) ==
          json_tokenizer->Encode(text, false));
  }
  CHECK(gguf_tokenizer->FindSpecial("<|eot|>") == 200008U);
}

}  // namespace

int main() {
  TestTiny();
  TestRejects();
  TestDrafterLayers();
  TestMmproj();
  TestReleased();
  return 0;
}
