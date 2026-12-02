# M1642 Scientific Battalion

Source: [HKOI Online Judge — M1642](https://judge.hkoi.org/task/M1642) · Standard I/O. (Task from NEERC 2013–14, Southern Subregion.)

## Problem

n soldiers stand in a row with IQ values a_1..a_n (n, m ≤ 5×10^5, a_i ≤ 10^6). The colonel performs m operations; operation j stops at position p_j. The soldier at p_j orders the soldiers at positions p_j..n to rearrange, but only those whose IQ is at most the IQ of the soldier at p_j obey: precisely, the positions i ≥ p_j with a_i ≤ a_{p_j} keep their positions as a set, and their values are sorted ascending into those positions (soldiers with larger IQ do not move). Output the number of inversions ("irregularity") of the initial arrangement and after each operation.

## Answer

[solution.cpp](solution.cpp). Key fact: an operation changes the total inversion count by exactly **minus the number of inversions inside the participant subsequence** before the operation. Indeed, pairs with exactly one endpoint outside the participant set depend only on the multiset of participant values: a pair with a non-participant ("wall", value > v) on the right is never an inversion, and with a wall on the left it always is; and the participant position set itself is unchanged by the operation.

The solution simulates the process with sqrt decomposition: each block keeps a sorted copy of its values; for an operation, participants are gathered in position order (blocks whose minimum exceeds v are skipped, and fully participating sorted blocks are processed run by run), their internal inversions are counted with a Fenwick tree over compressed values and subtracted from the running total, and the sorted participant values are written back.

Validated against a naive simulation on 200 random small instances (0 mismatches); the sample reproduces exactly (3, 2, 1, 1, 0).

**Limitation:** the worst case is O(n) per operation (when almost every soldier participates), so at the maximal constraints (n = m = 5×10^5) adversarial inputs can exceed the time limit; the simulation is exact for all inputs, and fast whenever operations touch few blocks or few participants. A fully polylogarithmic data structure for this operation is not known to us.

---
*Statement summarised from the task page. Copyright 2013–14 NEERC Southern Subregion organizer. Task used under fair use as a license was not specified.*
