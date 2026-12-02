# M1803 I love you I love you

Source: [HKOI Online Judge — M1803](https://judge.hkoi.org/task/M1803) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

An email (one line; sentences of letter-words separated by single spaces, each ending with a full stop; ≤ 10⁶ characters). Repeatedly delete the consecutive word triple "I love you" (case-sensitive) until none remains — deletions can create new occurrences — keeping the format intact; a sentence may disappear entirely, and at least one sentence is guaranteed to survive.

Samples: `Alice I love you. I love I love you you.` → `Alice.`; `Actually I love your sister.` is unchanged.

## Answer

[solution.cpp](solution.cpp). Deletions never cross a full stop, so each sentence reduces independently; a word stack (pop whenever the top three are I, love, you) computes the fully reduced sentence directly. Empty sentences are dropped and the rest rejoined with single spaces and full stops. Verified against naive repeated deletion on random texts.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
