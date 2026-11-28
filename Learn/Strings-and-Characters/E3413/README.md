# E3413 — Remove a Character

Source: https://judge.hkoi.org/task/E3413 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a word W and a target character T. Construct and output a new string containing all characters of W in their original order except any character equal to T. If every character matches T, output an empty line.

## Input

Two lines: the word W, then a single target character T.

## Output

Output the filtered string on a single line (an empty line if nothing remains).

## Constraints

- The word has 1 to 50 characters
- Lowercase English letters (a-z) only
- T is a lowercase English letter

## Samples

### Sample 1

Input:
```
banana
a
```

Output:
```
bnn
```

### Sample 2

Input:
```
xxxxx
x
```

Output:
```
(empty line)
```

### Sample 3

Input:
```
program
z
```

Output:
```
program
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
