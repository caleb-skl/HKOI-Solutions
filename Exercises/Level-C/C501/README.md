# C501 — Text Editor

Source: https://judge.hkoi.org/task/C501 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A minimalist text editor displays a single line of text with a cursor, initially at the very end of the initial string. Process M commands: `L` moves the cursor one character left (no-op at the beginning); `R` moves it one character right (no-op at the end); `B` deletes the character to the left of the cursor (no-op at the beginning); `P c` inserts the lowercase letter c to the left of the cursor. Print the final text after all commands. (The statement's first sentence reads "You is developing..." on the page — a typo there.)

## Input

The first line contains a string S, the initial text. The second line contains an integer M. Each of the next M lines contains one command in the format described.

## Output

Print a single line containing the final text after all commands have been processed.

## Samples

Sample 1 input:
```
abc
9
P d
P e
L
L
B
P f
R
P g
R
```
Sample 1 output:
```
abfdge
```

Sample 2 input:
```
edge
9
R
L
L
L
L
L
B
R
P a
```
Sample 2 output:
```
eadge
```

## Constraints

1 ≤ |S| ≤ 10^6; 1 ≤ M ≤ 10^6.

## Notes

Two stacks represent the text on either side of the cursor, so every command is O(1) amortised even for 10^6 commands (a single string with insertions in the middle would be O(N) per command).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
