# 01009 — Words

Source: https://judge.hkoi.org/task/01009 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A paragraph consists of one or more lines; each line consists of letters and blanks only. A word is a sequence of letters; two words are separated by one or more blanks. The words of a paragraph are determined uniquely except in the following cases:

1. There is a blank before the first word of a line, and the line is not the first line of the paragraph.
2. There is a blank after the last word of a line, and the line is not the last line of the paragraph.

In these cases there may be two possible ways to determine the words. Given the lines of a paragraph, determine its words: if they are determined uniquely, output them; otherwise output `Ambiguous.`

## Input

The input consists of an integer N on the first line, followed by N lines of the paragraph. Each line may contain blanks at the beginning and at the end. The length of each line is less than 80; N is less than 100.

## Output

If the words can be determined uniquely, print all the words in one line, separated by a single blank. Otherwise print `Ambiguous.`

## Samples

Sample 1 input:
```
3
This is a test
Hello  World
  Good luck!   
```
Sample 1 output:
```
This is a test Hello World Good luck!
```

## Constraints

Each line has length less than 80; N is less than 100.

## Notes

The archived program applies the two cases exactly as stated. One wrinkle: in the sample as rendered on the page, the third line appears to carry leading blanks, which under case 1 would make the paragraph ambiguous — yet the sample output is unique. The sample is consistent with the stated rule if those blanks belong to the end of the second line (leading blanks are routinely lost or shifted in rendered sample tables); taken literally as leading blanks on line 3, the sample and the rule conflict, and the archived program follows the rule. Words are taken as maximal runs of non-blank characters, which also reproduces the sample's `Good luck!` (the statement says lines contain letters and blanks only, but the sample's last word carries a `!`).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
