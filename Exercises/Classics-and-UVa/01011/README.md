# 01011 — Rectangles III

Source: https://judge.hkoi.org/task/01011 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A screen has 25 rows (numbered 0–24, top to bottom) and 80 columns (numbered 0–79, left to right), initially all spaces. Each rectangle is given by a character and four integers a, b, c, d, with corners (a, b), (c, b), (c, d), (a, d) — a and c are columns, b and d are rows. The rectangle's sides are drawn with the character. Rectangles are drawn in the order given, and each rectangle is opaque: drawing it overwrites everything in its area, with the character on its border and spaces in its interior (this is how the sample behaves — see the note). Print the final appearance of the screen.

## Input

The first line contains an integer N, the number of rectangles. Each of the following N lines contains a character and four integers a, b, c, d separated by spaces.

## Output

Print the final appearance of the screen: 25 lines of 80 characters.

## Samples

Sample 1 input:
```
4
X 22 2 40 10
Y 17 5 27 10
* 36 1 51 6
8 13 4 30 12
```
Sample 1 output:
```
(25 lines of 80 columns; rows 0 and 13–24 are blank. Row 1: 36 spaces then 16 '*'. Row 2: 22 spaces, 14 'X', '*', 14 spaces, '*'. Row 4: 13 spaces, 18 '8', 5 spaces, '*', 14 spaces, '*'. Row 6: 13 spaces, '8', 16 spaces, '8', 5 spaces, 16 '*'. Row 10: 13 spaces, '8', 16 spaces, '8', 10 'X'. Row 12: 13 spaces, 18 '8'. The full grid is reproduced in this folder's verification notes in the repository README history; the archived program reproduces it exactly.)
```

## Constraints

No bounds are stated on the page (the screen fixes rows 0–24 and columns 0–79).

## Notes

The statement says only that the character "is used to draw the sides"; the sample proves each rectangle is opaque — the 'Y' rectangle (17,5)–(27,10) lies entirely inside the later '8' rectangle and vanishes completely, and edges of the 'X' rectangle are erased where later rectangles cover them, including their interiors. So drawing a rectangle fills its whole area: border cells get the character, interior cells get spaces. The sample also fixes the coordinate order: (a, b) and (c, d) are (column, row) corners and the ranges are inclusive (the '*' rectangle spans columns 36–51 and rows 1–6). The page's small illustrative figure appears to show one row fewer than this reading gives; the sample output is decisive and the archived program follows it.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
