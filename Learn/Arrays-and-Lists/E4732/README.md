# E4732 — Word from Letter Tiles

Source: https://judge.hkoi.org/task/E4732 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given N letter tiles and a word. Each tile can be used at most once, and only for a letter identical to its own. Determine whether the word can be formed from the tiles, printing YES or NO. (The starter snippet on the page does not read the leading N line; the archived program reads the full input as specified.)

## Input

Line 1: N, the number of tiles. Line 2: N lowercase English letters, the tiles. Line 3: the word.

## Output

Print "YES" if the word can be formed using the tiles, "NO" otherwise.

## Constraints

- 1 ≤ N ≤ 100
- Each tile and each letter of the word is a lowercase English letter

## Samples

### Sample 1

Input:
```
5
a p p l e
apple
```

Output:
```
YES
```

### Sample 2

Input:
```
3
a b c
abcd
```

Output:
```
NO
```

### Sample 3

Input:
```
4
a a b c
aabc
```

Output:
```
YES
```

### Sample 4

Input:
```
4
a b c d
aabb
```

Output:
```
NO
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
