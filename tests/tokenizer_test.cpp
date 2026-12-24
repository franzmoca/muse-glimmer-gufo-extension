// Mostly needs the checkpoint's tokenizer.json: set MUSE_GLIMMER_MODEL to its
// directory. Reported as skipped otherwise, after the tests that do not.
#include "tokenizer.hpp"

#include <chrono>
#include <cstdlib>
#include <gufo/ext/gguf_reader.hpp>
#include <sstream>

#include "check.hpp"
#include "fixture.hpp"
#include "tiny_gguf.hpp"

using namespace gufo::models::muse_glimmer;

namespace {

void TestSpecialTokens() {
  std::string error;
  const test::TinyTokenizerGguf files;
  const auto reader = gufo::core::GgufReader::OpenFile(files.file, &error);
  CHECK(reader);
  const auto tokenizer = Tokenizer::FromGguf(*reader, &error);
  if (!tokenizer)
    std::fprintf(stderr, "%s\n", error.c_str());
  CHECK(tokenizer);
  using Ids = std::vector<TokenId>;
  CHECK(tokenizer->Encode("ab<|x|>ab<|x|>") == (Ids{256, 257, 256, 257}));
  CHECK(tokenizer->Encode("<|<|x|>") == (Ids{'<', '|', 257}));
  CHECK(tokenizer->Encode("<|xx|>") == (Ids{'<', '|', 'x', 'x', '|', '>'}));
  CHECK(tokenizer->Encode("<|x") == (Ids{'<', '|', 'x'}));

  // Openings without a special token take linear time. Reading to the end of
  // the text for each of these takes minutes.
  std::string text;
  for (int i = 0; i < 1'000'000; ++i)
    text += "<|";
  text += "|>";
  const auto start = std::chrono::steady_clock::now();
  CHECK(tokenizer->Encode(text).size() == text.size());
  CHECK(std::chrono::steady_clock::now() - start < std::chrono::seconds(20));
}

// llama.cpp names the same split pattern "inkling2" or "llama4".
void TestPreTokenizerNames() {
  const auto open = [](const char* pre, std::string* error) {
    const test::TinyTokenizerGguf files(pre);
    const auto reader = gufo::core::GgufReader::OpenFile(files.file, error);
    CHECK(reader);
    return Tokenizer::FromGguf(*reader, error);
  };
  std::string error;
  const auto inkling2 = open("inkling2", &error);
  const auto llama4 = open("llama4", &error);
  if (!llama4)
    std::fprintf(stderr, "%s\n", error.c_str());
  CHECK(inkling2 && llama4);
  for (const char* text : {"ab<|x|>ab", "It's 12345 abAB\n\n  ab//\n"})
    CHECK(llama4->Encode(text) == inkling2->Encode(text));
  CHECK(!open("llama-bpe", &error));
  CHECK(error.find("pre-tokenizer") != std::string::npos);
}

}  // namespace

int main() {
  TestSpecialTokens();
  TestPreTokenizerNames();
  std::string error;
  CHECK(!Tokenizer::Parse("{}", &error) && !error.empty());
  CHECK(!Tokenizer::FromDirectory("/nonexistent", &error));
  const char* directory = std::getenv("MUSE_GLIMMER_MODEL");
  if (directory == nullptr)
    return 77;
  const auto tokenizer = Tokenizer::FromDirectory(directory, &error);
  if (!tokenizer)
    std::fprintf(stderr, "%s\n", error.c_str());
  CHECK(tokenizer && tokenizer->size() == 202048);
  CHECK(tokenizer->FindSpecial("<|eot|>") == 200008U);
  CHECK(!tokenizer->FindSpecial("eot"));
  const auto fixture = test::LoadFixture("tokenizer.json");
  CHECK(fixture.find("cases")->size() > 20);
  for (const auto& value : fixture.find("cases")->items()) {
    const std::string text = value.member_str("text");
    std::istringstream list(value.member_str("ids"));
    const std::vector<TokenId> want{std::istream_iterator<TokenId>(list), {}};
    const auto got = tokenizer->Encode(text);
    if (got != want) {
      std::fprintf(stderr, "differs on: %s\n", text.substr(0, 200).c_str());
      CHECK(false);
    }
    CHECK(tokenizer->Decode(got) == text);
    CHECK(tokenizer->Decode(tokenizer->Encode(text, false)) == text);
  }
  // Text alone never gives a special token.
  for (const TokenId token : tokenizer->Encode("<|start|><|eot|>", false))
    CHECK(token < 200000);
  return 0;
}
