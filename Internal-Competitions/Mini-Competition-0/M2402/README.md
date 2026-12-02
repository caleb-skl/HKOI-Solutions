# M2402 Poem of Love

Source: [HKOI Online Judge — M2402](https://judge.hkoi.org/task/M2402) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Order N given uppercase words (N ≤ 10⁵, lengths 2–20) and concatenate them to maximise the number of (possibly boundary-spanning) occurrences of "LOVE" as a substring.

Sample: LOVELY, HELLO, VERY → 2 ("HELLOVERYLOVELY": one occurrence spans HELLO|VERY, one is inside LOVELY).

## Answer

[solution.cpp](solution.cpp). Occurrences are internal (fixed), crossing a join in exactly three ways (ends "L" + starts "OVE"; ends "LO" + starts "VE"; ends "LOV" + starts "E"), or spanning three words as L|"OV"|E with the middle word exactly "OV". With suffix/prefix classes s, p ∈ {0,1,2,3}, joins gain exactly on channels (1,3), (2,2), (3,1), and "OV" words are adapters between an s=1 offer and a p=1 need. Gain edges form a partial pairing; a sequence realises exactly the acyclic pairings. Classes linked by a channel form components, and a component with channel gain G on W words contributes min(G, W−1) — a saturated component forces a cycle that must drop one gain. The adapter count is enumerated over split breakpoints, diverting offers/needs greedily, with first/last word types enumerated. Verified against brute-force permutation search on 270 random and adversarial small word sets. (The judge page also lists a hidden post-contest Subtask 6, same constraints as Subtask 5, gating Accepted.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
