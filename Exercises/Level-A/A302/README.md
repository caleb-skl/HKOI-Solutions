# A302 — Bitwise DP

Source: https://judge.hkoi.org/task/A302 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N light bulbs, initially all off, and M buttons. Pressing button i toggles a specific subset of the bulbs (the i-th input line lists them). Determine the minimum number of button presses needed to turn all N bulbs on simultaneously, or report that it is impossible. (Pressing a button twice cancels out, so each button is pressed at most once and the order of presses does not matter.)

## Input

The first line contains two integers N and M (1 ≤ N ≤ 15, 1 ≤ M ≤ 100). Each of the next M lines starts with K_i followed by K_i distinct bulb indices (1-based) that button i toggles.

## Output

If it is impossible, output `impossible`. Otherwise output the minimum number of button presses.

## Samples

Sample 1 input:
```
4 5
3 1 3 4
3 2 3 4
2 2 3
1 3
1 4
```
Sample 1 output:
```
3
```

Sample 2 input:
```
3 2
2 1 2
2 3 2
```
Sample 2 output:
```
impossible
```

## Constraints

1 ≤ N ≤ 15; 1 ≤ M ≤ 100; 1 ≤ K_i ≤ N.

## Notes

DP over bulb-state bitmasks: dp[mask] is the minimum presses reaching exactly that set of lit bulbs; each button either is skipped or XORs its mask in. With N ≤ 15 there are only 2^15 states.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
