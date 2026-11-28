# D203 — Clap 7

Source: https://judge.hkoi.org/task/D203 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Count numbers starting from 1 in order. Whenever a number is a multiple of 7, or contains the digit 7, say "Clap" instead of the number. Output the first N numbers of this game, 10 per line.

## Input

One line: an integer N.

## Output

Output the first N numbers of the game; each line contains 10 numbers, separated by a single space.

## Constraints

- 1 ≤ N ≤ 10000

## Samples

### Sample 1

Input:
```
100
```

Output:
```
1 2 3 4 5 6 Clap 8 9 10
11 12 13 Clap 15 16 Clap 18 19 20
Clap 22 23 24 25 26 Clap Clap 29 30
31 32 33 34 Clap 36 Clap 38 39 40
41 Clap 43 44 45 46 Clap 48 Clap 50
51 52 53 54 55 Clap Clap 58 59 60
61 62 Clap 64 65 66 Clap 68 69 Clap
Clap Clap Clap Clap Clap Clap Clap Clap Clap 80
81 82 83 Clap 85 86 Clap 88 89 90
Clap 92 93 94 95 96 Clap Clap 99 100
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
