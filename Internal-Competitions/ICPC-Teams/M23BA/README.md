# M23BA Adjacent Checkers

Source: [HKOI Online Judge — M23BA](https://judge.hkoi.org/task/M23BA) · Interactive / function task (C++20 only) · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

On a 1 × N board (1 ≤ N ≤ 1000), Alice (first) and Bob alternately place a checker on an empty cell whose adjacent cells are also empty; the player who cannot move loses. Implement `bool adjacent_checkers(int N)`: if the first player wins under optimal play, play the game by calling `int place_checker(int x)` (1-indexed; it returns Bob's move, or −1 when the game ends, after which return true immediately); if the first player loses, return false immediately without any calls.

Sample runs: N = 5 is a first-player win (e.g. place 3, Bob plays 1, place 5, then −1); N = 4 is a first-player loss.

## Answer

[solution.cpp](solution.cpp). Placing at x makes x−1, x, x+1 unplayable forever, so the playable cells split into independent intervals, and a maximal interval of length L is a subgame with Grundy number g(0) = 0, g(L) = mex { g(max(0, p−2)) XOR g(max(0, L−p−1)) : p = 1..L } (playing at relative position p leaves lengths p−2 and L−p−1). The first player wins iff g(N) ≠ 0 (g(4) = 0, g(5) = 3); play then follows the standard strategy of always moving to total XOR 0, which wins against any opposing play. Validated against a mock grader: N = 1..14 against bitmask minimax with an optimal Bob, N = 1..200 against the Grundy prediction with an optimal Bob, and all winning N ≤ 120 against a random Bob.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
