# N1411 - 起床困難綜合症 (Getting-Up Difficulty Syndrome)

Source: HKOI Judge — NOI 2014 (External Competitions / NOI). Time limit 1.000 s; memory limit 256 MB.

## Problem

A chain of n gates applies operations in order: gate i replaces the current value v by v OR t_i, v XOR t_i, or v AND t_i. Choose the starting value x with 0 ≤ x ≤ m to maximise the final value. n up to 100,000; t_i, m up to 10^9.

## Sample

Gates `AND 5`, `OR 6`, `XOR 7` with m = 10 → `1`.

## Answer

See `solution.py`: the gates act bitwise, so precompute for each bit what the chain does to a 0 and to a 1; then choose x's bits from the most significant down, respecting the ≤ m prefix constraint (tight/loose), preferring the choice that makes the output bit 1 and breaking ties toward the freer state. Verified on the sample and against brute force on random small chains.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
