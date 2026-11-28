# D503 — Textual bar chart

Source: https://judge.hkoi.org/task/D503 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Draw a simple textual bar chart of 6 bars with given heights. The chart area is 10 lines high and 25 columns wide, surrounded by a frame made of '-', '|' and '+'. The background is the space character. Each bar is 3 columns wide, painted with '#'; bars are separated by one column, and the first bar starts one column inside the frame (so bar i occupies columns 2 + 4i to 4 + 4i of the chart area, counting from 1). SPECIAL I/O: input is read from standard input; output goes to the file chart.txt — any output to standard output is ignored. (The archived program writes chart.txt and also echoes the chart to standard output, which the judge ignores.)

## Input

Standard input: 6 integers in one line; the i-th integer is the height of the i-th bar from the left.

## Output

Write the framed chart to the file chart.txt, in exactly the format shown in the sample (12 lines: top border, 10 chart lines, bottom border).

## Constraints

- Each height is between 0 and 9 inclusive

## Samples

### Sample 1

Input:
```
5 2 6 1 0 9
```

Output:
```
+-------------------------+
|                         |
|                     ### |
|                     ### |
|                     ### |
|         ###         ### |
| ###     ###         ### |
| ###     ###         ### |
| ###     ###         ### |
| ### ### ###         ### |
| ### ### ### ###     ### |
+-------------------------+
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
