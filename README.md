# Muse Glimmer 1.5 for Gufo

Run Meta's **Muse Glimmer 1.5 30B** (dense, 1M context, vision, DFlash2
drafting) on a single AMD Strix Halo, from Meta's own INT4 weights or Unsloth's
GGUF files.

This is a [Gufo](https://github.com/gufo-org/gufo) source extension: it builds
into Gufo's OpenAI-compatible server, with its own HIP kernels for `gfx1151`.

- **Meta's INT4 as released.** It reads the packed safetensors directly, without
  conversion, and applies the rounding the model was trained with.
- **Fast decoding.** Meta's DFlash2 drafter proposes up to 15 tokens at a time.
  Replies are identical to plain decoding, greedy or seeded.
- **A complete server.** Gufo's text API with reasoning, native tool calls, JSON
  schemas, image input, and RAM and disk prompt caching.

Meta's INT4, one user, tokens per second
([BENCHMARKS.md](docs/models/muse-glimmer-1.5-30b/BENCHMARKS.md)):

| Reply | Plain | DFlash2 |
| --- | ---: | ---: |
| Code | 15.4 | 78.8 |
| Maths | 15.4 | 82.6 |
| Prose | 15.4 | 25.5 |

Prompts are read at 794 tokens per second. Eight users together get 165 on prose
with DFlash2.

Maintainer: Francesco Moca ([@franzmoca](https://github.com/franzmoca)).
[Report bugs here](https://github.com/franzmoca/muse-glimmer-gufo-extension/issues).

## Models

| Repository | Size | |
| --- | ---: | --- |
| [Muse-Glimmer-1.5-30B-INT4](https://huggingface.co/meta-models/Muse-Glimmer-1.5-30B-INT4) | 14.95 GiB | Text model and vision encoder |
| [Muse-Glimmer-1.5-30B-INT4-assistant](https://huggingface.co/meta-models/Muse-Glimmer-1.5-30B-INT4-assistant) | 1.63 GiB | DFlash2 drafter, optional |

The download commands below pin the latest revision of each repository on
December 20, 2026.

From [Unsloth's GGUF repository](https://huggingface.co/unsloth/Muse-Glimmer-1.5-30B-GGUF),
`UD-Q4_K_XL` and `UD-IQ4_XS` are measured too, with its DFlash2 drafter for
`--dflash-model` and its `mmproj` file for `--mmproj`. Meta's INT4 reads prompts
about 1.5 times as fast. Meta's own GGUF is not measured
([MODEL.md](docs/models/muse-glimmer-1.5-30b/MODEL.md#model-files)).

## Quick start

Add the extension to an installed Gufo v0.44.0 or later from the
[registry](https://github.com/gufo-org/gufo-extension):

```sh
gufo extension install muse_glimmer
```

It replaces `muse_glimmer` 0.5.0 and earlier, which are now
[`muse_legacy`](https://github.com/mecattaf/muse-legacy-gufo-extension) and serve
Muse Glimmer 1.0, the Jacobian lens and BF16 weights. The two can't be installed
together.

Or build Gufo with the extension. The `flake.lock` pins the Gufo revision it was
validated with (see [Gufo versions](#gufo-versions)):

```sh
git clone https://github.com/franzmoca/muse-glimmer-gufo-extension
cd muse-glimmer-gufo-extension
nix build    # ./result/bin/gufo
```

Without Nix, with
[Gufo's prerequisites](https://github.com/gufo-org/gufo#build-from-source):

```sh
git clone https://github.com/gufo-org/gufo
cd gufo
cmake --preset release -DGUFO_EXTENSION_DIRS=/path/to/muse-glimmer-gufo-extension
cmake --build --preset release --parallel 4
```

Check out the Gufo revision in the table below first.

Download the models and serve them with drafting:

```sh
hf download meta-models/Muse-Glimmer-1.5-30B-INT4 \
  --revision a40eef960bfbb0afd41ced4ba1fc168f46d968bf --local-dir muse/INT4
hf download meta-models/Muse-Glimmer-1.5-30B-INT4-assistant \
  --revision 1966a87abdb368b106ae19d1382667ecf6d0b928 --local-dir muse/assistant
./result/bin/gufo serve llm --model muse/INT4 \
  --speculative dflash2 --dflash-model muse/assistant
```

With an installed Gufo, run `gufo` instead of `./result/bin/gufo`. `--model` is
the directory for Meta's INT4 and the file for a GGUF. Without a drafter, the
server decodes one token at a time, except when it can copy earlier text.

## Gufo versions

The extension needs Gufo's extension API 0.3.116 or later, which Gufo has since
v0.44.0. Revisions are named as `git describe` gives them.

| Gufo | Commit | API | Date | Result |
| --- | --- | --- | --- | --- |
| main (v0.44.0-76) | `ae2856c3` | 0.3.127 | 2026-12-23 | Builds with `nix build`. Not tested further |
| v0.44.0 | `6162ae2b` | 0.3.122 | 2026-12-20 | Pinned in `flake.nix`. All `muse_glimmer.*` tests and all serving checks pass with INT4, and the `drafting` check with both GGUFs. Measured in [BENCHMARKS.md](docs/models/muse-glimmer-1.5-30b/BENCHMARKS.md) |

## Releases

Each release is tagged `vX.Y.Z` with its notes from
[CHANGELOG.md](CHANGELOG.md) on the
[releases page](https://github.com/franzmoca/muse-glimmer-gufo-extension/releases).
Its `flake.lock` pins the Gufo revision it was validated with, so a flake can
pin a release, and Renovate can raise the tag:

```nix
inputs.muse-glimmer.url = "github:franzmoca/muse-glimmer-gufo-extension/v0.6.1";
# packages: muse-glimmer.packages.x86_64-linux.default
```

Leave out `inputs.muse-glimmer.inputs.gufo.follows`: overriding Gufo builds a
pair the release was not checked with.

## Image input

Send images as `image_url` parts with a data URL. The encoder is part of Meta's
INT4 directory, so leave `--mmproj` out there; for a GGUF model, pass its `mmproj`
file. An image takes up to 4,096 tokens, about one per 28 × 28 pixels, and larger
ones are scaled down.

The first image loads the encoder, which then keeps about 4 GB of memory. A
1920 × 1080 image takes 2.3 seconds to encode. Video is not supported.

## Reasoning and tools

- Reasoning effort sets the template's reasoning strength: `low` 8, `medium`
  32, `high` 256, `xhigh` and the default 512.
- With thinking off the model answers directly, except when tools are offered:
  it then reasons at strength 8, because it has to choose between answering and
  calling.
- With tools, automatic choice and parallel calls allowed, calls are not
  constrained by a grammar. `tool_choice: required` and
  `parallel_tool_calls: false` are.

## Options

| Option | Default | |
| --- | --- | --- |
| `--context N` | 262,144 | Tokens a session holds, at most 1,048,576. The default takes 1.3 GB per session |
| `--speculative dflash2\|off` | `off` (`dflash2` with `--dflash-model`) | Draft with DFlash2 |
| `--dflash-model PATH` | | The drafter: Meta's directory or a GGUF file |
| `--current-date YYYY-MM-DD` | today | The date in the system prompt. By default it changes at midnight, and prompts saved the day before are read again. A fixed date keeps them, and makes replies repeatable, but the model takes it for today |
| `--cache-disk PATH` | | Keep prompts on disk. Hashes the weights at startup, about 7 seconds with the files in memory |

## Documentation

- [MODEL.md](docs/models/muse-glimmer-1.5-30b/MODEL.md): the architecture, files,
  memory, code map, drafting, vision and correctness reference.
- [BENCHMARKS.md](docs/models/muse-glimmer-1.5-30b/BENCHMARKS.md): speed, and how
  it was measured.
- [QUALITY.md](docs/models/muse-glimmer-1.5-30b/QUALITY.md): accuracy against the
  references, transformers and llama.cpp.
- [EXPERIMENTS.md](docs/models/muse-glimmer-1.5-30b/EXPERIMENTS.md): what was
  tried, kept or not, with its numbers.
- [BACKLOG.md](docs/models/muse-glimmer-1.5-30b/BACKLOG.md): open work.

## License

MIT, see [LICENSE](LICENSE). The pre-tokenizer and its Unicode tables come from
Gufo's Inkling 2 support
([LICENSES/inkling2-gufo.txt](LICENSES/inkling2-gufo.txt)). The data in those
tables is under the Unicode License v3
([LICENSES/unicode-3.0.txt](LICENSES/unicode-3.0.txt)). The weights are
downloaded separately under Meta's terms (Apache 2.0, with a usage policy).
