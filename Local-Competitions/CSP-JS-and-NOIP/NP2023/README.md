# NP2023 — 移球遊戲 (Ball-Moving Game)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP2023). Time limit 1.000 s, memory limit 512 MB. Special judge. (The problem statement is © China Computer Federation.)

## Problem

There are `n + 1` poles, numbered `1 .. n + 1`. Poles `1 .. n` each start with `m` balls stacked bottom-to-top; pole `n + 1` starts empty. The `n * m` balls come in `n` colours, with exactly `m` balls of each colour, initially mixed arbitrarily.

A move takes the top ball of one pole `x` and places it on top of another pole `y`, provided pole `x` is non-empty and pole `y` currently holds at most `m - 1` balls (so no pole ever holds more than `m` balls).

The goal is to reach a state where all balls of each colour stand on a single pole (which pole gets which colour is unrestricted), using **at most 820000 moves**. Any valid move sequence is accepted (special judge); a solution is guaranteed to exist.

Constraints: `2 ≤ n ≤ 50`, `2 ≤ m ≤ 400`.

Input is read from `ball.in`: the first line gives `n m`; then `n` lines each give `m` integers, the colours on pole `i` from bottom to top. Output goes to `ball.out`: the first line is the number of moves `k` (`0 ≤ k ≤ 820000`), followed by `k` lines `x y` describing the moves.

### Sample

Input:

```
2 3
1 1 2
2 1 2
```

One valid output:

```
6
1 3
2 3
2 3
3 1
3 2
3 2
```

Starting from pole 1 = `1 1 2`, pole 2 = `2 1 2`, pole 3 empty, these moves end with pole 1 = `1 1 1` and pole 2 = `2 2 2`.

## Answer

**Documentation only — no solution is filed for this task.**

This is a constructive sorting problem whose difficulty is the move budget.
The total spare capacity across all poles is exactly `m` slots, so at any
moment the "room" available outside any one pole equals the number of balls
that pole has sent away. Gathering one colour onto a single collector pole
therefore has to interleave skimming that colour's balls with parking the
other colours' balls in the room freed by the skimming itself, and a correct
construction has to account for that room budget exactly, phase by phase.
Several candidate constructions were designed and simulated during the
archive work, but none was verified to stay within the 820000-move cap on
the maximal cases (`n = 50`, `m = 400`), so no solution is included rather
than filing an unverified one.
