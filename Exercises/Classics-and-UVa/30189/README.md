# 30189 — Minesweeper UVA

Source: https://judge.hkoi.org/task/30189 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Have you ever played Minesweeper? The goal of the game is to find where all the mines are within an M×N field. To help you, the game shows a number in a square which tells you how many mines there are adjacent to that square. Given a field with mines represented by '*', produce the field of counts.

## Input

The input will contain multiple test cases. Each test case is a field. The first line of each test case contains two integers n and m (0 < n, m ≤ 100), where n is the number of rows and m is the number of columns. The next n lines contain m characters each ('*' for a mine and '.' for an empty square). The last test case is followed by a line containing two zeroes (0 0).

## Output

For each test case, print the message "Field #x:", where x is the number of the field starting from 1. Then, for each row, print a line with the number of neighbouring mines for each square. Squares with mines should print '*' instead of a number. Separate the output for consecutive fields with an empty line.

## Samples

Sample 1 input:
```
4 4
*...
....
.*..
....
3 5
**...
.....
.*...
0 0
```
Sample 1 output:
```
Field #1:
*100
2210
1*10
1110

Field #2:
**100
33200
1*100
```

## Notes

This is UVa 10189. The archived program counts the (up to) eight neighbouring mines for each empty square. The statement's aside that "a 20x20 field has 9 mines around a square" is impossible (a square has at most 8 neighbours) and its "fields of up to 10x10" remark conflicts with the Input section's n, m ≤ 100; neither affects the counting rule. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
