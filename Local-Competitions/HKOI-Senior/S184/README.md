# S184 — Bogo Translate

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S184). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A dictionary of N ≤ 300 pairs maps words of language A to language B (A-words distinct). For each of M ≤ 10000 tasks: convert every word of the sentence through the dictionary (unknown words stay unchanged), then rearrange the words by the sentence structures PattA and PattB — if PattA[i] = PattB[j], the i-th word becomes the j-th word of the output.

Note: the worked example printed on the page contradicts its own dictionary (it maps charlie → charli but then keeps "charlie" in the converted sentence). All four samples follow the stated convert-then-permute rule, which is what is implemented here.

## Answer

`solution.cpp` (C++20) stores the dictionary in a hash map and applies the two steps literally per task: translate each word, then place word i at the position where PattA[i] occurs in PattB.

## Verification

All 4 judge samples reproduced exactly, including the permutation-only cases with N = 0 (Sample 3) and the SVO → SOV reordering (Sample 4).
