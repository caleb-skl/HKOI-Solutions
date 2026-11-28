# E3214 — Adjacent Character Pairs

Source: https://judge.hkoi.org/task/E3214 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: count the number of adjacent character pairs where both characters are the same (word[i] == word[i+1]); e.g. "bookkeeper" has 3: oo, kk, ee. The supplied program's fault is the loop running `for i in range(len(word))`, which indexes word[i+1] out of range on the last iteration; the fix inside the DEBUG region is range(len(word) - 1).

## Input

A single line containing the string `word`.

## Output

Output the number of adjacent equal character pairs.

## Constraints

- The word has 1 to 100 characters
- Lowercase English letters (a-z) only

## Samples

### Sample 1

Input:
```
bookkeeper
```

Output:
```
3
```

### Sample 2

Input:
```
abc
```

Output:
```
0
```

### Sample 3

Input:
```
aabbcc
```

Output:
```
3
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
