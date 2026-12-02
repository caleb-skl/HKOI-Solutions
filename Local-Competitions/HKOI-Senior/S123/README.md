# S123 — Songs

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S123). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given the sorted set of notes in a song and the sorted set of notes an instrument can play, find the smallest key x ≥ 0 (every song note increased by x) such that all shifted notes are playable, or print "Impossible".

## Answer

`solution.cpp` (C++20). The smallest song note must land on a playable note, so the only candidates are x = p_j − song[0] ≥ 0; they are tried in increasing order and each is checked against a hash set of the playable notes (A, B ≤ 3000).

## Verification

Both samples reproduced (1 and "Impossible"). 300 random small cases match brute force over all keys.
