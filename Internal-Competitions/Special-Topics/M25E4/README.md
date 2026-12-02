# M25E4 MIPS A Symphony of Lights

Source: [HKOI Online Judge — M25E4](https://judge.hkoi.org/task/M25E4) · Standard I/O, MIPS assembly only · Time limit 1.000 s · Memory limit 256 MB · Special Topics.

## Problem

N skyscrapers stand in a row. The input lists the order a₁ … a_N (1 ≤ N ≤ 100,000, one integer per line) in which they are lit. The first can be any skyscraper; after that, each skyscraper lit must be adjacent to one already lit. Output "Maybe" if the order is possible, else "Fail". (Sample 2 contains a repeated value despite the printed "a_i are distinct" — a repeat can never be legal, and the sample indeed answers Fail.)

## Answer

[solution.asm](solution.asm) — the set of lit skyscrapers is always one interval, so the whole state is its two ends `lo, hi`: a new building is legal exactly when it equals lo − 1 or hi + 1 (which also rejects repeats automatically, since a lit building lies inside the interval). Keeping no array matters: SPIM's data segment cannot hold 100,000 flags. Verified on the SPIM emulator: both samples, monotone and boundary orders, 60 random orders against a brute-force checker, and a full N = 100,000 order.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
