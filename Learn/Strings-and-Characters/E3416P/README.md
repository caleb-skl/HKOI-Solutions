# E3416P — Replace One Character (Python)

Source: https://judge.hkoi.org/task/E3416P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a word W, a 1-based position P and a replacement character R. Construct and output a new string where the character in W at position P is replaced by R, keeping every other character unchanged.

## Input

Three lines: the word W; an integer P; a single replacement character R.

## Output

Output the changed word on one line.

## Constraints

- The word has 1 to 50 characters
- Lowercase English letters (a-z) only
- 1 ≤ P ≤ length(W)
- R is a single visible, non-whitespace ASCII character

## Samples

### Sample 1

Input:
```
plane
3
u
```

Output:
```
plune
```

### Sample 2

Input:
```
apple
1
O
```

Output:
```
Opple
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
