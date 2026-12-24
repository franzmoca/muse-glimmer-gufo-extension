# Checks of release 0.6.1

Gufo v0.44.0 (`6162ae2b`), December 24, 2026: the tests, then
`tools/check_serving.py --date 2026-12-23` with Meta's INT4 and its drafter, and with
both GGUF files, the GGUF drafter and `--mmproj`. `long` was run with
`--lengths 64000 250000`. Two checks ran at a time, except the last, `drafting` with
INT4, so only its speeds count.

## tests

```text
Start 253: muse_glimmer.chat_template
 1/15 Test #253: muse_glimmer.chat_template .......   Passed    0.05 sec
      Start 254: muse_glimmer.config
 2/15 Test #254: muse_glimmer.config ..............   Passed    0.05 sec
      Start 255: muse_glimmer.draft_policy
 3/15 Test #255: muse_glimmer.draft_policy ........   Passed    0.05 sec
      Start 256: muse_glimmer.gguf
 4/15 Test #256: muse_glimmer.gguf ................   Passed    2.60 sec
      Start 257: muse_glimmer.output_stream
 5/15 Test #257: muse_glimmer.output_stream .......   Passed    0.05 sec
      Start 258: muse_glimmer.tokenizer
 6/15 Test #258: muse_glimmer.tokenizer ...........   Passed    0.40 sec
      Start 259: muse_glimmer.vision
 7/15 Test #259: muse_glimmer.vision ..............   Passed    0.24 sec
      Start 260: muse_glimmer.weights
 8/15 Test #260: muse_glimmer.weights .............   Passed    0.39 sec
      Start 261: muse_glimmer.projection
 9/15 Test #261: muse_glimmer.projection ..........   Passed    1.10 sec
      Start 262: muse_glimmer.attention
10/15 Test #262: muse_glimmer.attention ...........   Passed    0.20 sec
      Start 263: muse_glimmer.executor
11/15 Test #263: muse_glimmer.executor ............   Passed    1.20 sec
      Start 264: muse_glimmer.session
12/15 Test #264: muse_glimmer.session .............   Passed    0.58 sec
      Start 265: muse_glimmer.drafter
13/15 Test #265: muse_glimmer.drafter .............   Passed    2.10 sec
      Start 266: muse_glimmer.vision_encoder
14/15 Test #266: muse_glimmer.vision_encoder ......   Passed    0.44 sec
      Start 267: muse_glimmer.gguf_gpu
15/15 Test #267: muse_glimmer.gguf_gpu ............   Passed    0.32 sec

100% tests passed out of 15

Label Time Summary:
cpu             =   3.83 sec*proc (8 tests)
gfx1151         =   5.93 sec*proc (7 tests)
gpu             =   5.93 sec*proc (7 tests)
hip             =   5.93 sec*proc (7 tests)
muse_glimmer    =   9.76 sec*proc (15 tests)

Total Test time (real) =   9.77 sec
```

## chat

```text
ok   reasoning, then an answer
ok   no reasoning
ok   second turn
ok   two tool calls
ok   answer from tool results
ok   required tool call
ok   JSON schema
ok   JSON schema in the prompt: 62 tokens more
ok   reasoning budget
ok   two at once
ok   eight at once
ok   no protocol marker in any reply
```

## errors

```text
ok   drafted: a bad image is refused, with a message
ok   drafted: the next request after a bad image is served
ok   drafted: a prompt longer than the context is refused, with a message
ok   drafted: the next request after a prompt longer than the context is served
ok   drafted: plain, streamed and whole replies are the same, 76 tokens, finish stop
ok   drafted: tools, streamed and whole replies are the same, 84 tokens, finish tool_calls
ok   drafted: JSON schema, streamed and whole replies are the same, 90 tokens, finish stop
ok   drafted: a reply to cut, 17 tokens
ok   drafted: stop 'Thames' cuts a whole reply
ok   drafted: stop 'Thames' cuts a streamed reply
ok   plain: a bad image is refused, with a message
ok   plain: the next request after a bad image is served
ok   plain: a prompt longer than the context is refused, with a message
ok   plain: the next request after a prompt longer than the context is served
ok   plain: plain, streamed and whole replies are the same, 76 tokens, finish stop
ok   plain: tools, streamed and whole replies are the same, 84 tokens, finish tool_calls
ok   plain: JSON schema, streamed and whole replies are the same, 90 tokens, finish stop
ok   plain: a reply to cut, 17 tokens
ok   plain: stop 'Thames' cuts a whole reply
ok   plain: stop 'Thames' cuts a streamed reply
ok   no protocol marker in any reply
```

## cache

```text
ok   long prompt: 0 of 14570 tokens reused
ok   second turn: 14605 of 14620 tokens reused
ok   same prompt again: 14570 of 14570 tokens reused
ok   after a restart: 14570 of 14570 tokens reused
ok   no protocol marker in any reply
```

## images

```text
ok   plain: one image
ok   plain: second turn, 491 of 508 tokens reused
ok   plain: another image of the same size
ok   plain: two images
ok   plain: beside another chat
ok   drafted: one image
ok   drafted: second turn, 491 of 508 tokens reused
ok   drafted: another image of the same size
ok   drafted: two images
ok   drafted: beside another chat
ok   the same reply with and without drafting
ok   no protocol marker in any reply
```

## drafting

```text
ok   code, greedy: 15.4 tok/s plain, 78.8 drafted, 336 of 829 verified drafts accepted
ok   code, sampled: 15.4 tok/s plain, 77.3 drafted, 335 of 914 verified drafts accepted
ok   maths, greedy: 15.4 tok/s plain, 82.6 drafted, 339 of 796 verified drafts accepted
ok   maths, sampled: 15.4 tok/s plain, 65.4 drafted, 323 of 1022 verified drafts accepted
ok   prose, greedy: 15.4 tok/s plain, 25.5 drafted, 198 of 1255 verified drafts accepted
ok   prose, sampled: 15.4 tok/s plain, 24.1 drafted, 109 of 832 verified drafts accepted
ok   held out explanation, greedy: 15.4 tok/s plain, 29.2 drafted, 73 of 426 verified drafts accepted
ok   held out Python, greedy: 15.4 tok/s plain, 148.9 drafted, 65 of 82 verified drafts accepted
ok   held out extraction, greedy: 15.4 tok/s plain, 190.7 drafted, 71 of 74 verified drafts accepted
ok   held out translation, greedy: 15.4 tok/s plain, 23.3 drafted, 23 of 222 verified drafts accepted
ok   reasoning: 15.8 tok/s plain, 80.2 drafted, 337 of 806 verified drafts accepted
ok   JSON schema: 15.3 tok/s plain, 74.6 drafted, 61 of 171 verified drafts accepted
ok   code beside prose: 15.0 tok/s plain, 77.9 drafted, 338 of 619 verified drafts accepted
ok   prose beside code: 15.0 tok/s plain, 25.2 drafted, 200 of 1015 verified drafts accepted
ok   no protocol marker in any reply
```

## long

```text
63524 tokens, 0 reused, 123.2 s, prefill 523 tok/s, decode 34.4 tok/s, finish stop
     63524 tokens, 47104 reused, 37.3 s, prefill 482 tok/s, decode 24.0 tok/s, finish stop
     63524 tokens, 47104 reused, 36.3 s, prefill 482 tok/s, decode 24.6 tok/s, finish stop
     63524 tokens, 47104 reused, 36.2 s, prefill 482 tok/s, decode 25.0 tok/s, finish stop
     63524 tokens, 47104 reused, 37.2 s, prefill 482 tok/s, decode 20.7 tok/s, finish stop
     63524 tokens, 47104 reused, 36.5 s, prefill 482 tok/s, decode 20.0 tok/s, finish stop
     63524 tokens, 47104 reused, 36.8 s, prefill 478 tok/s, decode 24.4 tok/s, finish stop
     63524 tokens, 47104 reused, 37.3 s, prefill 482 tok/s, decode 24.1 tok/s, finish stop
     63524 tokens, 47104 reused, 35.7 s, prefill 482 tok/s, decode 25.2 tok/s, finish stop
     63524 tokens, 47104 reused, 36.7 s, prefill 482 tok/s, decode 30.6 tok/s, finish stop
     63524 tokens, 47104 reused, 37.0 s, prefill 482 tok/s, decode 22.9 tok/s, finish stop
ok   64000: 11 of 11 facts
     63533 tokens, 47104 reused, 40.1 s, prefill 483 tok/s, decode 30.6 tok/s, finish stop
ok   64000: all in order
     63531 tokens, 47104 reused, 35.9 s, prefill 483 tok/s, decode 42.0 tok/s, finish stop
ok   64000: sum of two
     63529 tokens, 47104 reused, 40.0 s, prefill 479 tok/s, decode 22.0 tok/s, finish stop
ok   64000: an absent one
     247443 tokens, 0 reused, 645.4 s, prefill 384 tok/s, decode 27.7 tok/s, finish stop
     247443 tokens, 245760 reused, 9.3 s, prefill 273 tok/s, decode 27.0 tok/s, finish stop
     247443 tokens, 245760 reused, 13.3 s, prefill 274 tok/s, decode 17.4 tok/s, finish stop
     247443 tokens, 245760 reused, 8.7 s, prefill 274 tok/s, decode 23.3 tok/s, finish stop
     247443 tokens, 245760 reused, 9.9 s, prefill 274 tok/s, decode 20.0 tok/s, finish stop
     247443 tokens, 245760 reused, 13.3 s, prefill 274 tok/s, decode 17.1 tok/s, finish stop
     247443 tokens, 245760 reused, 8.7 s, prefill 274 tok/s, decode 27.4 tok/s, finish stop
     247443 tokens, 245760 reused, 12.5 s, prefill 274 tok/s, decode 19.8 tok/s, finish stop
     247443 tokens, 245760 reused, 14.3 s, prefill 237 tok/s, decode 16.3 tok/s, finish stop
     247443 tokens, 245760 reused, 14.8 s, prefill 234 tok/s, decode 21.0 tok/s, finish stop
     247443 tokens, 245760 reused, 8.0 s, prefill 271 tok/s, decode 28.2 tok/s, finish stop
ok   250000: 11 of 11 facts
     247452 tokens, 245760 reused, 14.6 s, prefill 271 tok/s, decode 23.9 tok/s, finish stop
ok   250000: all in order
     247450 tokens, 245760 reused, 8.7 s, prefill 272 tok/s, decode 24.8 tok/s, finish stop
ok   250000: sum of two
     247448 tokens, 245760 reused, 15.1 s, prefill 271 tok/s, decode 18.6 tok/s, finish stop
ok   250000: an absent one
ok   no protocol marker in any reply
```

## images, UD-Q4_K_XL

```text
ok   plain: one image
ok   plain: second turn, 491 of 508 tokens reused
ok   plain: another image of the same size
ok   plain: two images
ok   plain: beside another chat
ok   drafted: one image
ok   drafted: second turn, 491 of 508 tokens reused
ok   drafted: another image of the same size
ok   drafted: two images
ok   drafted: beside another chat
ok   the same reply with and without drafting
ok   no protocol marker in any reply
```

## cache, UD-Q4_K_XL

```text
ok   long prompt: 0 of 14570 tokens reused
ok   second turn: 14608 of 14623 tokens reused
ok   same prompt again: 14570 of 14570 tokens reused
ok   after a restart: 14570 of 14570 tokens reused
ok   no protocol marker in any reply
```

## drafting, UD-Q4_K_XL

```text
ok   code, greedy: 3.0 tok/s plain, 40.6 drafted, 342 of 754 verified drafts accepted
ok   code, sampled: 3.2 tok/s plain, 34.4 drafted, 330 of 955 verified drafts accepted
ok   maths, greedy: 3.1 tok/s plain, 40.7 drafted, 341 of 760 verified drafts accepted
ok   maths, sampled: 3.4 tok/s plain, 32.2 drafted, 326 of 965 verified drafts accepted
ok   prose, greedy: 3.1 tok/s plain, 13.4 drafted, 217 of 1098 verified drafts accepted
ok   prose, sampled: 2.6 tok/s plain, 15.8 drafted, 203 of 1272 verified drafts accepted
ok   held out explanation, greedy: 2.3 tok/s plain, 15.9 drafted, 69 of 309 verified drafts accepted
ok   held out Python, greedy: 2.3 tok/s plain, 165.6 drafted, 66 of 73 verified drafts accepted
ok   held out extraction, greedy: 2.3 tok/s plain, 154.6 drafted, 71 of 74 verified drafts accepted
ok   held out translation, greedy: 2.2 tok/s plain, 19.9 drafted, 23 of 233 verified drafts accepted
ok   reasoning: 2.1 tok/s plain, 23.1 drafted, 338 of 798 verified drafts accepted
ok   JSON schema: 2.0 tok/s plain, 20.5 drafted, 63 of 172 verified drafts accepted
ok   code beside prose: 3.9 tok/s plain, 23.1 drafted, 341 of 623 verified drafts accepted
ok   prose beside code: 3.9 tok/s plain, 7.6 drafted, 216 of 905 verified drafts accepted
ok   no protocol marker in any reply
```

## images, UD-IQ4_XS

```text
ok   plain: one image
ok   plain: second turn, 491 of 508 tokens reused
ok   plain: another image of the same size
ok   plain: two images
ok   plain: beside another chat
ok   drafted: one image
ok   drafted: second turn, 491 of 508 tokens reused
ok   drafted: another image of the same size
ok   drafted: two images
ok   drafted: beside another chat
ok   the same reply with and without drafting
ok   no protocol marker in any reply
```

## cache, UD-IQ4_XS

```text
ok   long prompt: 0 of 14570 tokens reused
ok   second turn: 14606 of 14621 tokens reused
ok   same prompt again: 14570 of 14570 tokens reused
ok   after a restart: 14570 of 14570 tokens reused
ok   no protocol marker in any reply
```

## drafting, UD-IQ4_XS

```text
ok   code, greedy: 13.4 tok/s plain, 75.4 drafted, 342 of 760 verified drafts accepted
ok   code, sampled: 13.4 tok/s plain, 56.1 drafted, 322 of 996 verified drafts accepted
ok   maths, greedy: 13.4 tok/s plain, 78.1 drafted, 344 of 739 verified drafts accepted
ok   maths, sampled: 13.4 tok/s plain, 58.7 drafted, 289 of 898 verified drafts accepted
ok   prose, greedy: 13.4 tok/s plain, 24.4 drafted, 215 of 1106 verified drafts accepted
ok   prose, sampled: 13.4 tok/s plain, 20.7 drafted, 182 of 1331 verified drafts accepted
ok   held out explanation, greedy: 13.4 tok/s plain, 24.9 drafted, 40 of 200 verified drafts accepted
ok   held out Python, greedy: 13.4 tok/s plain, 153.3 drafted, 66 of 73 verified drafts accepted
ok   held out extraction, greedy: 13.4 tok/s plain, 163.9 drafted, 71 of 75 verified drafts accepted
ok   held out translation, greedy: 13.4 tok/s plain, 20.6 drafted, 24 of 257 verified drafts accepted
ok   reasoning: 13.6 tok/s plain, 65.3 drafted, 333 of 831 verified drafts accepted
ok   JSON schema: 13.3 tok/s plain, 56.4 drafted, 57 of 154 verified drafts accepted
ok   code beside prose: 13.0 tok/s plain, 70.6 drafted, 341 of 618 verified drafts accepted
ok   prose beside code: 13.0 tok/s plain, 23.3 drafted, 211 of 893 verified drafts accepted
ok   no protocol marker in any reply
```
