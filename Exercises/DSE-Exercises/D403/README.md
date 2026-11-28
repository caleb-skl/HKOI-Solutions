# D403 — Scrabble

Source: https://judge.hkoi.org/task/D403 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a set of tiles, each bearing an upper-case letter, a word can be formed if and only if the multiset of letters of the word is a subset of the multiset of the tiles: each letter in the word must appear on the tiles at least as many times as it appears in the word. For example, with tiles OURHSE, HOUSE can be formed but HOURSE cannot (not enough U's). Check each of N words. (An earlier load showed the length limits as 20 and a Sample 2 whose outputs contradicted this rule; the version archived here is the stable one.)

## Input

Line 1: a string S, the letters on the tiles. Line 2: N, the number of words to check. The next N lines each contain a word. All letters are upper-case.

## Output

For each word, output "Yes" if it can be formed, "No" otherwise, on a separate line.

## Constraints

- 1 ≤ length of S ≤ 10
- 1 ≤ N ≤ 100
- 1 ≤ length of each word ≤ 10

## Samples

### Sample 1

Input:
```
OURHSE
3
HOUSE
SOUR
MORE
```

Output:
```
Yes
Yes
No
```

### Sample 2

Input:
```
DOREMGALIR
4
RIDE
RIDDLE
RAIL
MAIL
```

Output:
```
Yes
No
Yes
Yes
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
