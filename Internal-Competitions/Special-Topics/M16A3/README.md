# M16A3 MIPS Counting Sort

Source: Internal Competitions / Special Topics — M16A3 MIPS Counting Sort (2016 Misc CS Topics (IV) Mini Comp A, by microtony). MIPS assembly only, 1.000 s / 256 MB.

## Problem

Read N (1 ≤ N ≤ 100) and then N integers, each between 0 and 100 inclusive (one per line); print them in non-decreasing order, one per line. Sample: 4 / 50 100 0 50 → 0, 50, 50, 100. Despite the title, the statement requires only the sorted output, not a particular algorithm — but the value range makes counting sort the natural fit.

## Answer

A 101-word count array in `.data` (404 bytes — small enough for SPIM's data segment, cf. the M25E4 note), tally each input, then print each value as many times as its count. Validated on the real SPIM emulator: the sample plus 30 random arrays up to N = 100 — all exact.

File: `solution.asm` (MIPS assembly, SPIM syscalls).
