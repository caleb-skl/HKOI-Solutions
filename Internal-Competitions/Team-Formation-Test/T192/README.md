# T192 Colorful Strip

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T192). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A strip of N cells coloured R/G/B supports Q events: type 1 assigns a whole interval to one colour; type 2 cyclically shifts an interval's colours (R→G→B→R); type 3 asks, for an interval [x, y], how many subarrays inside it contain all three colours. N, Q ≤ 4×10^5.

## Answer

By inclusion–exclusion, the number of colourful subarrays of a range of length L is L(L+1)/2 − Σ_c A_c + Σ_c M_c, where A_c counts subarrays avoiding colour c (a sum of len(len+1)/2 over the maximal blocks of non-c cells) and M_c counts monochromatic subarrays of colour c (the same formula over blocks of c). A lazy segment tree stores, per node and per colour, the block statistics for both "≠ c" and "= c" (total block contribution plus prefix and suffix block lengths), which merge in O(1) per colour. Range assignment rebuilds a node from its length and colour; a cyclic shift permutes the three colours' statistics, so both lazy operations are O(1) per node and every event costs O(log N).

Validation: both official samples reproduce exactly, and 300 randomised small cases (N ≤ 9, random event sequences) match a brute-force simulation — zero mismatches. Nothing was submitted to the judge; solutions are written and tested locally only.
