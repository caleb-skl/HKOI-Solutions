# 01012 — Allocating School Places

Source: https://judge.hkoi.org/task/01012 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N schools, each with a 2-digit code and a number of places, and S students, each with a 4-digit student number, three school choices in order of preference, and an examination score. Students are allocated in descending order of score: each student gets the first of his/her three choices that still has a vacant place, or nothing if all three are full. For each school, output the number of students allocated and their average score (mean, rounded to 2 decimal places).

## Input

The first line is N. The next N lines give a school code and its number of places. The next line is S. The next S lines give: student number, first choice, second choice, third choice, examination score.

## Output

The output has N + 2 lines. Line 1 is the header: 'School' in columns 1–6, 'No. of students' in columns 11–25, 'Average score' in columns 30–42. Line 2 is 42 '*' characters. Each remaining line covers one school in ascending code order: the school code in columns 3–4, the number of students right-justified ending at column 18, and the average score (2 decimal places) right-justified ending at column 38; every line is padded with spaces to column 42.

## Samples

Sample 1 input:
```
3
23 4
46 2
87 7
10
1387 23 46 87 45.8
0026 46 87 23 84.25
0503 46 23 87 60
3146 87 23 46 35.4
7162 87 46 23 42.87
0005 23 87 46 74.2
1300 46 23 87 73.92
3140 46 23 87 25.9
1005 23 46 87 70
2418 87 23 46 48
```
Sample 1 output:
```
School    No. of students    Average score
******************************************
  23             4               62.50    
  46             2               79.09    
  87             4               38.04    
```

## Constraints

No bounds are stated on the page.

## Notes

Scores are handled as exact decimals and the average is rounded half-up to 2 places — the sample's 79.085 → 79.09 requires this (binary floating point would give 79.08). The page does not state a tie-break for equal scores (the archived program keeps the input order) nor the average of a school with no students (the archived program prints 0.00).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
