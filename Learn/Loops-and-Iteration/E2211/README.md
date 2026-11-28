# E2211 — Initialize Before the Loop

Source: https://judge.hkoi.org/task/E2211 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the marked region of the supplied program so that `count` is initialised before the loop. In the starter, `count = 0` sits inside the loop, resetting it every iteration; the fix is to initialise `count` once before the loop and increment it inside. The loop runs N times and the program outputs the final value of `count`.

## Input

The input contains one integer N.

## Output

Output the final value of `count`.

## Constraints

- 0 ≤ N ≤ 20

## Samples

### Sample 1

Input:
```
5
```

Output:
```
5
```

### Sample 2

Input:
```
0
```

Output:
```
0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
