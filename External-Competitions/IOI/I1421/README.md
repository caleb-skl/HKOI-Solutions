# I1421 - Gondola

Source: HKOI Judge — IOI 2014 "Gondola" (External Competitions / IOI)

Note on the statement: the judge serves two versions of this page. The version archived here (the majority version, internally consistent, all of whose samples check out) is the one below. Another served version states the same rules less precisely, and its extracted samples contradict its own rules; it could not be verified.

## Problem

A Ferris wheel has N gondolas numbered 1 to N in a fixed circular order. Each gondola occupies a fixed slot; slot i originally holds gondola i. When a gondola breaks down it is taken out and replaced in the same slot by the lowest-numbered unused replacement gondola (the spares are numbered N+1, N+2, ...). The gondolas that broke, in the order they broke, form the replacement sequence.

You are given the gondola sequence: the numbers of the gondolas around the wheel, read in circular order starting from an unknown position. Depending on the subtask (given as the first input number):

- Subtasks 1-3 (checking): decide whether the sequence could arise. Output 1 for yes, 0 for no.
- Subtasks 4-6 (construction): if the sequence could arise, output one possible replacement sequence: the number L of breakdowns, then the L gondola numbers in the order they broke, one per line. If L = 0, or the sequence is invalid, output 0.
- Subtasks 7-10 (counting): output the number of distinct replacement sequences that could produce the given sequence, modulo 1,000,000,009. Output 0 if the sequence is invalid, 1 if it is valid with no breakdowns.

What makes a sequence possible: its values are distinct; every value at most N must sit in its own slot (so such a value fixes the slot of every position: a value x can only be followed circularly by x+1, wrapping from N to 1, among values at most N — in particular 4 cannot appear just before 3, and 1 cannot appear just before 5 when N = 5); and the number of spares present equals the number of original gondolas absent.

## Input

The first line gives the subtask number (1 to 10). The second line gives N. The third line gives the N integers of the gondola sequence.

## Output

As described above, depending on the subtask.

## Samples

Checking (subtask, N, sequence -> output):

- 1, 7, `1 2 3 4 5 6 7` -> 1
- 1, 6, `3 4 5 6 1 2` -> 1
- 1, 7, `1 5 3 4 2 7 6` -> 0
- 1, 4, `4 3 2 1` -> 0
- 2, 7, `1 2 3 4 5 6 5` -> 0
- 3, 7, `2 3 4 9 6 7 1` -> 1
- 3, 5, `10 4 3 11 12` -> 0

Construction:

- 4, 3, `3 1 4` -> `1` then `2`
- 4, 5, `5 1 2 3 4` -> `0`
- 5, 7, `2 3 4 9 6 7 1` -> `2` then `5`, `8`

Counting:

- 7, 4, `1 2 7 6` -> 2
- 8, 7, `2 3 4 12 6 7 1` -> 1
- 9, 4, `4 7 4 7` -> 0
- 10, 2, `3 4` -> 2

## Constraints

Checking subtasks: N up to 100,000, values up to 250,000. Counting subtasks: N up to 100,000, values up to 10^9 (subtask 10).

## Answer

See `solution.py`. Validity is checked by anchoring the slots on any surviving original gondola. For counting, the absent spares are processed in increasing order: an absent spare u may be inserted into the replacement chain of any slot whose final spare exceeds u, independently of the other absent spares, giving a product of choice counts; if no original gondola survives, the slots are determined only up to rotation, contributing a factor N. Construction assigns each absent spare greedily to an eligible slot and emits the gondola that breaks at each event.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2014 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
