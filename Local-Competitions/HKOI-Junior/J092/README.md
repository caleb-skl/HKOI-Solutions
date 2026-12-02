# J092 Dictionary

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J092). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given N ≤ 30 words over the capital letters, select the fewest words whose letters together cover all 26 letters, or print Impossible if even all the words together cannot.

## Answer

Exact set cover by branch and bound: first discard duplicate masks and any word whose letter set is contained in another word's (it can never be strictly better). Then depth-first search that branches on the words containing the first still-uncovered letter, ordered by new coverage, pruned by the bound ⌈uncovered / best single-word gain⌉ and a memo of masks already visited at no-greater depth; a greedy cover supplies the initial upper bound.

Validation: both samples behave as required (a 5-word cover, and Impossible), and 80 random dictionaries with up to 16 words agree with brute-force enumeration by subset size, checking both the minimum size and the coverage of the printed words. Nothing was submitted to the judge; solutions are written and tested locally only.
