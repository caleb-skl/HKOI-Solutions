# M1735 Fibonacci Word II

Source: [HKOI Online Judge — M1735](https://judge.hkoi.org/task/M1735) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

The infinite Fibonacci word is defined by F(1) = 0, F(2) = 01, F(n+2) = F(n+1)F(n). Given exactly five 01-strings, each of length up to 10⁵, decide for each whether it is a substring of F(∞).

Sample: 01010 → YES, 11 → NO, 000 → NO, 010010 → YES, 1010010010 → YES.

## Answer

[solution.cpp](solution.cpp). The word is the fixed point of h(0) = 01, h(1) = 0, whose block parsing is unique (every 1 closes a 01 block). A string is a factor iff its preimage under the parsing is again a factor: a leading 1 is the tail of a 01 block begun earlier and contributes a leading 0 to the preimage; the rest tiles into 01 (→ 0) and 0 (→ 1) blocks; a trailing 0 may be a complete 0 block or the start of a 01 block, giving two preimages to try. Length ≤ 2 factors are 0, 1, 00, 01, 10, and 11 / 000 never occur. (An earlier draft dropped the leading block's preimage symbol and wrongly accepted e.g. 10101; the validator's exhaustive check caught it.) Verified on the sample, exhaustively on all binary strings up to length 11 against the generated word, and on 200 random strings up to length 200.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
