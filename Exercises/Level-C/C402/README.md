# C402 — Stone Game

Source: https://judge.hkoi.org/task/C402 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There is one pile with N stones. Two players take turns; in each turn, a player removes between 1 and K stones inclusive. The player who takes the last stone wins. Assuming both players play optimally, determine the winner.

## Input

The input contains two integers N and K.

## Output

Output `First` if the first player has a winning strategy, or `Second` otherwise.

## Samples

Sample 1 input:
```
6 2
```
Sample 1 output:
```
Second
```

Sample 2 input:
```
20 3
```
Sample 2 output:
```
Second
```

Sample 3 input:
```
21 3
```
Sample 3 output:
```
First
```

## Constraints

1 ≤ N, K ≤ 10^18.

## Notes

The first player loses exactly when N is a multiple of K + 1: whatever they take (1..K stones), the second player takes the complementary amount to bring the round total to K + 1, and takes the last stone.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
