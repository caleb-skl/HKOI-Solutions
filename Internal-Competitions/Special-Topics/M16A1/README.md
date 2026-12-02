# M16A1 MIPS Integer Division

Source: Internal Competitions / Special Topics — M16A1 MIPS Integer Division (2016 Misc CS Topics (IV) Mini Comp A, by microtony). MIPS assembly only, 1.000 s / 256 MB.

## Problem

Read two integers A and B (one per line, 1 ≤ A, B ≤ 2³¹ − 1) and print the quotient A / B on the first line and the remainder A mod B on the second. Sample: 17, 5 → 3, 2. The page prints no syscall spec; as with the other MIPS tasks on this judge, the standard SPIM syscall set is used (5 read int, 1 print int, 11 print char, 10 exit).

## Answer

Read both values, `div`, print `mflo` and `mfhi` separated by newlines. Validated on the real SPIM emulator: the sample plus 30 random pairs across the full range — all exact.

File: `solution.asm` (MIPS assembly, SPIM syscalls).
