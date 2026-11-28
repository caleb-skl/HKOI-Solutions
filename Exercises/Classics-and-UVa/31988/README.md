# 31988 — Broken Keyboard (a.k.a. Beiju Text)

Source: https://judge.hkoi.org/task/31988 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You're typing a long text with a broken keyboard. The only problem with the keyboard is that sometimes the 'Home' key or the 'End' key gets automatically pressed (internally). You're given a text where each character is either a lowercase or uppercase letter, a digit, or an underscore, and there may also be '[' and ']' characters. A '[' means the 'Home' key is pressed (go to the beginning of the current line) and a ']' means the 'End' key is pressed (go to the end of the current line). Print out the resulting text, after simulating the movements of the keyboard.

## Input

The input consists of several lines, each with at least one and at most 100,000 letters, underscores and the two special characters '[' and ']'. The input ends with a line containing 'EOF'.

## Output

For each line of input, output a line containing the resulting text.

## Samples

Sample 1 input:
```
This_is_a_[Beiju]_text
[[]][][]Happy_Birthday_to_Tsinghua_University
```
Sample 1 output:
```
BeijuThis_is_a__text
Happy_Birthday_to_Tsinghua_University
```

## Notes

This is UVa 10298's classic companion problem (Beiju text). The archived program accumulates the text in chunks: text typed after a '[' goes into a new chunk at the front (each '[' starts a fresh front chunk, since the cursor returns to position 0), text typed after a ']' (or at the start) appends at the end. The page says the input ends with a line containing "a single character 'EOF'" (sic); the program stops at a line that is exactly EOF, or at end of input.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
