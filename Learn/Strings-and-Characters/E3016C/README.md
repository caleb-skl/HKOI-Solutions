# E3016C — Number Then Whole-Line Input (C++)

Source: https://judge.hkoi.org/task/E3016C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: read an integer from the first line and a whole line of text from the second line, then output the whole line. The supplied program's fault is that after `cin >> number`, the leftover newline makes the first getline return empty. The fix inside the DEBUG region is to discard the leftover newline (one extra getline, or cin.ignore()) before reading the real line.

## Input

Line 1: an integer N. Line 2: a complete line of text S, which may contain spaces.

## Output

Output the complete second line S exactly as read.

## Constraints

- 1 ≤ N ≤ 100
- 1 ≤ length of S ≤ 100
- Printable ASCII only

## Samples

### Sample 1

Input:
```
17
Hello, whole line!
```

Output:
```
Hello, whole line!
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
