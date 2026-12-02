# M25E3 MIPS Fibonacci Sequence

Source: [HKOI Online Judge — M25E3](https://judge.hkoi.org/task/M25E3) · Standard I/O, MIPS assembly only · Time limit 1.000 s · Memory limit 256 MB · Special Topics.

## Problem

Read N (1 ≤ N ≤ 40) and output F_N of the Fibonacci sequence with F₁ = F₂ = 1. Samples: 1 → 1; 3 → 2; 5 → 5; 40 → 102334155.

## Answer

[solution.asm](solution.asm) — read N with syscall 5, iterate the pair (F_{i−1}, F_i) up to N (F₄₀ = 102334155 fits in a signed 32-bit register), print with syscall 1. Verified for every N from 1 to 40 with a local MIPS interpreter, and cross-checked on the SPIM emulator itself (the task page does not specify a dialect).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
