# S063 — Squareland

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S063). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An N×N grid (N ≤ 1000) of currencies (letters). A trade alliance is a 4-connected component of equal letters. Change one country's currency to form the largest possible alliance; output the country, the new currency, and the alliance size (any optimal answer).

## Answer

`solution.cpp` (C++20). Label all components and their sizes. Changing cell v to a letter L gives an alliance of 1 + the sizes of the distinct adjacent components of letter L; scan every cell against each distinct neighbouring letter. The optimum is always attained by a genuine change — a cell adjacent to the largest component can join it for size + 1 — so no-op changes never need considering.

## Verification

The sample ("2 3 A", 6) is reproduced. 150 random small grids match brute force over all single-cell changes to all 26 letters, both in the claimed size and in the emitted change achieving it.
