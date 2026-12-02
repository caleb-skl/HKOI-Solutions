# NP2104 — 小熊的果籃 (fruit)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2104). Time limit 1.000 s, memory 512 MB. File I/O: read from fruit.in, write to fruit.out. (The problem statement is © China Computer Federation.)

## Problem

A row of n ≤ 2·10⁵ fruits, each an apple (1) or an orange (0). A "block" is a maximal run of equal fruits. Repeatedly, take the leftmost fruit of every current block simultaneously as one basket, remove them, and let the survivors re-form blocks (two blocks of the same kind merge when everything between them is gone). Output the fruit numbers of each basket in increasing order, one basket per line.

## Answer

`solution.cpp` (C++17). A linked list of blocks, each holding a queue of its fruit numbers. Each round pops the front of every block into the basket, then rebuilds the list dropping empty blocks and splicing equal neighbours together. The total work is O(n): each round visits each live block once, and the number of block-round incidences is O(n) because a block alive in round r has survived r − 1 rounds and merging only shrinks the block count.

## Verification

Both samples reproduce. 200 random arrays (n ≤ 30) against a direct round-by-round simulation: 0 mismatches. n = 2·10⁵ stress patterns (alternating, single block, blocks of 450) each run in under 0.1 s.
