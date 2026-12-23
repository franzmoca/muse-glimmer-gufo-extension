# Checks of release 0.6.0

Gufo v0.44.0 (`6162ae2b`), Meta's INT4 with its drafter, December 23, 2026: the
tests, then `tools/check_serving.py`. `long` was run with `--lengths 64000 250000`
and again with 64500.

## tests

```text
Start 261: muse_glimmer.projection
 9/15 Test #261: muse_glimmer.projection ..........   Passed    1.12 sec
      Start 262: muse_glimmer.attention
10/15 Test #262: muse_glimmer.attention ...........   Passed    0.19 sec
      Start 263: muse_glimmer.executor
11/15 Test #263: muse_glimmer.executor ............   Passed    1.17 sec
      Start 264: muse_glimmer.session
12/15 Test #264: muse_glimmer.session .............   Passed    0.58 sec
      Start 265: muse_glimmer.drafter
13/15 Test #265: muse_glimmer.drafter .............   Passed    2.27 sec
      Start 266: muse_glimmer.vision_encoder
14/15 Test #266: muse_glimmer.vision_encoder ......   Passed    0.35 sec
      Start 267: muse_glimmer.gguf_gpu
15/15 Test #267: muse_glimmer.gguf_gpu ............   Passed    0.38 sec

100% tests passed out of 15

Label Time Summary:
cpu             =   1.76 sec*proc (8 tests)
gfx1151         =   6.06 sec*proc (7 tests)
gpu             =   6.06 sec*proc (7 tests)
hip             =   6.06 sec*proc (7 tests)
muse_glimmer    =   7.83 sec*proc (15 tests)

Total Test time (real) =   7.83 sec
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
ok   held out Python, greedy: 15.4 tok/s plain, 148.8 drafted, 65 of 82 verified drafts accepted
ok   held out extraction, greedy: 15.4 tok/s plain, 190.6 drafted, 71 of 74 verified drafts accepted
ok   held out translation, greedy: 15.4 tok/s plain, 23.3 drafted, 23 of 222 verified drafts accepted
ok   reasoning: 15.8 tok/s plain, 80.3 drafted, 337 of 806 verified drafts accepted
ok   JSON schema: 15.3 tok/s plain, 74.8 drafted, 61 of 171 verified drafts accepted
ok   code beside prose: 15.0 tok/s plain, 77.9 drafted, 338 of 619 verified drafts accepted
ok   prose beside code: 15.0 tok/s plain, 25.2 drafted, 200 of 1015 verified drafts accepted
ok   no protocol marker in any reply
```

## long

```text
63524 tokens, 0 reused, 101.3 s, prefill 634 tok/s, decode 62.5 tok/s, finish stop
     63524 tokens, 47104 reused, 31.3 s, prefill 556 tok/s, decode 43.6 tok/s, finish stop
     63524 tokens, 47104 reused, 30.6 s, prefill 557 tok/s, decode 44.9 tok/s, finish stop
     63524 tokens, 47104 reused, 30.6 s, prefill 558 tok/s, decode 45.5 tok/s, finish stop
     63524 tokens, 47104 reused, 31.3 s, prefill 556 tok/s, decode 37.7 tok/s, finish stop
     63524 tokens, 47104 reused, 30.8 s, prefill 558 tok/s, decode 36.4 tok/s, finish stop
     63524 tokens, 47104 reused, 30.8 s, prefill 557 tok/s, decode 44.3 tok/s, finish stop
     63524 tokens, 47104 reused, 31.2 s, prefill 557 tok/s, decode 44.2 tok/s, finish stop
     63524 tokens, 47104 reused, 30.4 s, prefill 556 tok/s, decode 45.9 tok/s, finish stop
     63524 tokens, 47104 reused, 30.9 s, prefill 558 tok/s, decode 56.1 tok/s, finish stop
     63524 tokens, 47104 reused, 31.2 s, prefill 556 tok/s, decode 41.8 tok/s, finish stop
ok   64000: 11 of 11 facts
     63533 tokens, 47104 reused, 32.8 s, prefill 558 tok/s, decode 55.4 tok/s, finish stop
ok   64000: all in order
     63531 tokens, 47104 reused, 30.6 s, prefill 556 tok/s, decode 76.1 tok/s, finish stop
ok   64000: sum of two
     63529 tokens, 47104 reused, 32.7 s, prefill 556 tok/s, decode 40.0 tok/s, finish stop
ok   64000: an absent one
     247443 tokens, 0 reused, 572.9 s, prefill 432 tok/s, decode 49.0 tok/s, finish stop
     247443 tokens, 245760 reused, 7.3 s, prefill 304 tok/s, decode 46.5 tok/s, finish stop
     247443 tokens, 245760 reused, 9.6 s, prefill 303 tok/s, decode 30.4 tok/s, finish stop
     247443 tokens, 245760 reused, 7.0 s, prefill 303 tok/s, decode 39.9 tok/s, finish stop
     247443 tokens, 245760 reused, 7.7 s, prefill 303 tok/s, decode 35.0 tok/s, finish stop
     247443 tokens, 245760 reused, 9.6 s, prefill 303 tok/s, decode 29.8 tok/s, finish stop
     247443 tokens, 245760 reused, 7.0 s, prefill 303 tok/s, decode 47.2 tok/s, finish stop
     247443 tokens, 245760 reused, 9.3 s, prefill 303 tok/s, decode 33.3 tok/s, finish stop
     247443 tokens, 245760 reused, 9.5 s, prefill 303 tok/s, decode 30.3 tok/s, finish stop
     247443 tokens, 245760 reused, 9.8 s, prefill 303 tok/s, decode 37.4 tok/s, finish stop
     247443 tokens, 245760 reused, 6.6 s, prefill 303 tok/s, decode 49.1 tok/s, finish stop
ok   250000: 11 of 11 facts
     247452 tokens, 245760 reused, 10.3 s, prefill 303 tok/s, decode 42.5 tok/s, finish stop
ok   250000: all in order
     247450 tokens, 245760 reused, 7.0 s, prefill 303 tok/s, decode 43.9 tok/s, finish stop
ok   250000: sum of two
     247448 tokens, 245760 reused, 10.5 s, prefill 303 tok/s, decode 32.9 tok/s, finish stop
ok   250000: an absent one
ok   no protocol marker in any reply
```

## long-64500

```text
64063 tokens, 0 reused, 104.0 s, prefill 623 tok/s, decode 59.3 tok/s, finish stop
     64063 tokens, 63488 reused, 2.7 s, prefill 511 tok/s, decode 43.9 tok/s, finish stop
     64063 tokens, 63488 reused, 2.5 s, prefill 511 tok/s, decode 49.7 tok/s, finish stop
     64063 tokens, 63488 reused, 2.2 s, prefill 511 tok/s, decode 59.0 tok/s, finish stop
     64063 tokens, 63488 reused, 4.4 s, prefill 510 tok/s, decode 38.9 tok/s, finish stop
     64063 tokens, 63488 reused, 3.5 s, prefill 512 tok/s, decode 46.9 tok/s, finish stop
     64063 tokens, 63488 reused, 2.1 s, prefill 512 tok/s, decode 50.2 tok/s, finish stop
     64063 tokens, 63488 reused, 2.1 s, prefill 510 tok/s, decode 56.1 tok/s, finish stop
     64063 tokens, 63488 reused, 2.3 s, prefill 508 tok/s, decode 52.3 tok/s, finish stop
     64063 tokens, 63488 reused, 3.6 s, prefill 510 tok/s, decode 44.0 tok/s, finish stop
     64063 tokens, 63488 reused, 2.0 s, prefill 511 tok/s, decode 60.0 tok/s, finish stop
ok   64500: 11 of 11 facts
     64072 tokens, 63488 reused, 3.9 s, prefill 504 tok/s, decode 68.2 tok/s, finish stop
ok   64500: all in order
     64070 tokens, 63488 reused, 2.2 s, prefill 504 tok/s, decode 55.3 tok/s, finish stop
ok   64500: sum of two
     64068 tokens, 63488 reused, 4.5 s, prefill 495 tok/s, decode 36.7 tok/s, finish stop
ok   64500: an absent one
ok   no protocol marker in any reply
```
