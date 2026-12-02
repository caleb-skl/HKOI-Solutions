# M25E1 MIPS A+B or A-B?

Source: [HKOI Online Judge — M25E1](https://judge.hkoi.org/task/M25E1) · Standard I/O, MIPS assembly only · Time limit 1.000 s · Memory limit 256 MB · Special Topics.

## Problem

Read two integers A and B (−100 ≤ A, B ≤ 100), one per line, and output (A + B) | (A − B), where | is the bitwise OR. Samples: (4, 2) → 6; (2, 4) → −2; (7, 6) → 13; (6, 7) → −1; (−3, −1) → −2.

## Answer

[solution.asm](solution.asm) — read both integers with syscall 5, compute `add`, `sub` and `or`, print with syscall 1, exit with syscall 10 (standard SPIM convention; the task page does not specify a dialect). Verified on all five samples and a grid sweep of A, B ∈ [−100, 100] against the same computation in Python, using a local MIPS interpreter, and cross-checked on the SPIM emulator itself.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
