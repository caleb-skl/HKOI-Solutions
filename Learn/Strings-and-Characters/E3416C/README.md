# E3416C — Replace One Character (C++)

Source: https://judge.hkoi.org/task/E3416C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a word W, a 1-based position P and a replacement character R. Modify the character in W at position P to R, keeping every other character unchanged, and output the modified string.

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

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
