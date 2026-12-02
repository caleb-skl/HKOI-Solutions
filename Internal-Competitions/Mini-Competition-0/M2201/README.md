# M2201 Wordle

Source: [HKOI Online Judge — M2201](https://judge.hkoi.org/task/M2201) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Given N candidate five-letter words (distinct letters) and M guesses with B/Y/G patterns that may be mutually inconsistent, output every candidate matching all patterns literally (G: same letter here; Y: letter present but not here; B: letter absent), or `No solution`. N ≤ 10⁵, M ≤ 10.

Samples: CARGO/BYYYB leaves GRASP and GREAT; two identical GGGGG guesses leave WORDS; GGGBG plus GGGGG is contradictory.

## Answer

[solution.cpp](solution.cpp). Direct literal filter per candidate and guess — with distinct letters in every word there are no multiplicity subtleties. Verified against an independent filter on random word/guess sets; all samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
