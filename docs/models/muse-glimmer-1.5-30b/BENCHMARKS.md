# Muse Glimmer 1.5 30B benchmarks

AMD Ryzen AI MAX+ 395 (Radeon 8060S, `gfx1151`), 128 GB unified memory. Release
0.6.1 on Gufo v0.44.0 (`6162ae2b`), December 24, 2026, unless a section says
otherwise. Speeds are tokens per second.

## Registry benchmarks

Measured through `gufo serve llm` with Gufo's `model-bench`, greedy, thinking
off, one timed run per cell after a warm-up, a fresh server per table. The data
is in [benchmarks.json](benchmarks.json), the settings in
[bench.json](artifacts/bench.json). Each prompt has 2,048 new tokens and each
reply 128. Prose is a mixed writing task; repetitive replies repeat text from
the prompt, which is the best case for drafting.

Meta's template names the date in the system prompt, and with another date the
model writes another reply. These runs use `--current-date 2026-12-23`, the date of
0.6.0's: all 48 recorded replies are the same as then, and every speed is within
3.5%. Each prose figure is one reply, and how well it can be drafted depends on its
text: with the next day's date, single-user prose with INT4 was 19% slower to 20%
faster.

### One user, Meta's INT4

| Tokens before | Prefill | Decode, no drafter | DFlash2, prose | DFlash2, repetitive |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 793 | 15.2 | 30.5 | 197 |
| 4,096 | 755 | 15.2 | 28.8 | 169 |
| 8,192 | 737 | 15.0 | 32.0 | 170 |
| 16,384 | 697 | 14.9 | 28.8 | 168 |
| 32,768 | 624 | 14.9 | 33.3 | 183 |
| 65,536 | 538 | 14.6 | 28.6 | 172 |

### One user, Unsloth's `UD-Q4_K_XL`

| Tokens before | Prefill | Decode, no drafter | DFlash2, prose | DFlash2, repetitive |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 515 | 14.5 | 29.9 | 186 |
| 4,096 | 493 | 14.4 | 29.8 | 162 |
| 8,192 | 468 | 14.2 | 29.4 | 161 |
| 16,384 | 462 | 14.2 | 29.7 | 158 |
| 32,768 | 431 | 14.0 | 27.3 | 174 |

### One user, Unsloth's `UD-IQ4_XS`

| Tokens before | Prefill | Decode, no drafter | DFlash2, prose | DFlash2, repetitive |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 487 | 13.3 | 26.5 | 170 |
| 4,096 | 460 | 13.3 | 27.4 | 164 |
| 8,192 | 453 | 13.1 | 27.7 | 162 |
| 16,384 | 444 | 13.1 | 30.5 | 146 |
| 32,768 | 420 | 17.2[^lookup] | 26.7 | 159 |

[^lookup]: Faster than the rows above because prompt lookup, which copies earlier
    text and also works without a drafter, found something to copy in this reply.
    Plain decoding at this depth takes about 13 tokens per second.

INT4 was measured up to 65,536 tokens and the GGUF models up to 32,768. 0.6.0 read
prompts with INT4 at 431 tokens per second after 131,072 tokens and at 301 after
262,144, and decoded at 13.8 and 12.5.

### Several users

Tokens per second of all users together. Every reply was checked to be the same
as when it runs alone without the drafter.

Meta's INT4:

| Users | No drafter | DFlash2, prose | DFlash2, repetitive |
| ---: | ---: | ---: | ---: |
| 1 | 15.2 | 33.2 | 197 |
| 2 | 29.6 | 62.7 | 324 |
| 4 | 55.7 | 108.8 | 408 |
| 6 | 79.2 | 142.1 | 473 |
| 8 | 100.3 | 164.6 | 461 |

`UD-Q4_K_XL`:

| Users | No drafter | DFlash2, prose | DFlash2, repetitive |
| ---: | ---: | ---: | ---: |
| 1 | 15.3 | 31.6 | 187 |
| 2 | 29.5 | 60.0 | 328 |
| 4 | 56.3 | 98.8 | 407 |
| 6 | 79.3 | 126.4 | 466 |
| 8 | 100.8 | 142.2 | 452 |

`UD-IQ4_XS`:

| Users | No drafter | DFlash2, prose | DFlash2, repetitive |
| ---: | ---: | ---: | ---: |
| 1 | 13.3 | 27.0 | 171 |
| 2 | 25.8 | 51.1 | 296 |
| 4 | 49.2 | 85.3 | 385 |
| 6 | 69.9 | 99.8 | 424 |
| 8 | 88.6 | 110.0 | 413 |

### Startup and memory

Time until the server answers, with the files not yet in memory, and the most GPU
memory in use with one session of 262,144 tokens and no drafter. That includes the
2.5 GiB in use before the server started:

| Model | Ready | 2,048-token prompt | 4,096 more after 16,384 |
| --- | ---: | ---: | ---: |
| INT4 | 7.0 s | 20.4 GiB | 20.9 GiB |
| UD-Q4_K_XL | 6.7 s | 23.2 GiB | 23.9 GiB |
| UD-IQ4_XS | 7.0 s | 24.0 GiB | 24.6 GiB |

### Changes to the driver

`model-bench` ran with two changes for this model. Its timing, tolerances and
reply checks are the original ones.

- Meta's template opens a conversation with about 136 tokens of system text.
  `model-bench` measures that once and subtracts it from every turn, which made
  turns after a cached prefix too short. They get those tokens back.
- Before a round of several users, the prompt is read once alone. With a drafter,
  the first of several equal prompts is read whole while the others start from
  its saved state and read one token. The two ways use different kernels and
  round differently, with or without a drafter, so replies could differ in
  wording. Now all users start from the saved state.

## Drafting, served

`tools/check_serving.py drafting` with Meta's INT4: 400 tokens per reply through
`gufo serve llm`, one prompt each. Replies are identical with and without the
drafter. [Output](artifacts/2026-12-24-release/checks.md#drafting)

| Reply | Plain | DFlash2, greedy | DFlash2, temperature 0.8 |
| --- | ---: | ---: | ---: |
| Code | 15.4 | 78.8 | 77.3 |
| Maths | 15.4 | 82.6 | 65.4 |
| Prose | 15.4 | 25.5 | 24.1 |

Code beside prose: 77.9 and 25.2, against 15.0 each without drafting.

On December 19 greedy code and maths ran at 87.3 and 88.8, and sampled replies
slower than now. 0.2.0 gives the same greedy replies as 0.6.0 at 78.3, 82.1 and
25.4, so 0.6.0 did not slow them down.

## Long prompts, served

Measured with 0.6.0. 0.6.1 finds the same facts
([output](artifacts/2026-12-24-release/checks.md#long)); it ran beside other checks, so
its times are not comparable.

`tools/check_serving.py long`, with Meta's INT4 and drafting. A question after the
first reuses the text from the prompt cache. Outputs of
[both](artifacts/2026-12-23-release/checks.md#long) and of the
[first length](artifacts/2026-12-23-release/checks.md#long-64500) repeated:

| Prompt | Read | First answer after | Later answers after |
| ---: | ---: | ---: | ---: |
| 64,063 tokens | 623 | 1 min 44 s | 2 to 5 s |
| 247,443 tokens | 432 | 9 min 33 s | 7 to 11 s |

How much is reused depends on where the last saved state falls. With a text 539
tokens shorter, 47,104 tokens were reused instead of 63,488, and later answers
took about 31 s.

## Forward times

Before 0.6.0, Meta's INT4.

Milliseconds per forward with the drafter loaded (`muse_glimmer_draft_probe ...
bench`):

| Depth | 1 row | 4 rows | 8 rows | 12 rows | 16 rows | Draft |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 2,048 | 66.9 | 67.6 | 68.4 | 69.4 | 70.4 | 11.4 |
| 34,816 | 69.5 | 71.0 | 73.1 | 75.9 | 78.8 | 11.5 |

Computing the drafter's context adds about 1 ms to a forward.

These are from before E14, which made forwards at 262,000 tokens 10% (1 row) to
17% (16 rows) faster; its table in [EXPERIMENTS.md](EXPERIMENTS.md) goes to
1,000,000 tokens.

## llama.cpp

`e922afc6e` (ROCm) with Meta's INT4 GGUF and DFlash drafter, December 18, 2026.
Its prompts are not those of the tables above, and it was not run again for 0.6.0.

| Depth | Prefill | Decode |
| ---: | ---: | ---: |
| 0 | 464 tok/s | 14.07 tok/s |
| 16,384 | 419 tok/s | 13.86 tok/s |
| 32,768 | 366 tok/s | 13.65 tok/s |

With the drafter: 39.7 to 49.6 tok/s for code, 49.0 for maths, 15 to 24 for
prose.

## Images

`muse_glimmer_vision_probe MODEL IMAGE time`, after the first image. That one
also uploads the weights, 0.7 s.

| Image | Resized | Tokens | Prepare | Encode |
| --- | --- | ---: | ---: | ---: |
| 512 × 384 | 532 × 392 | 266 | 4 ms | 148 ms |
| 1210 × 845 | 1204 × 840 | 1,290 | 19 ms | 777 ms |
| 1920 × 1080 | 1932 × 1092 | 2,691 | 44 ms | 1,911 ms |
| 4000 × 3000 | 2044 × 1540 | 4,015 | 220 ms | 3,418 ms |
