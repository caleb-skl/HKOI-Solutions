# 05013 — NOI Team Formation Test

Source: https://judge.hkoi.org/task/05013 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The HKOI will select three students to form a team to participate in NOI. The selection is based on the score of the students in the HKOI final. The team should consist of the three students with the highest total score. The team should contain at least one girl; if the team formed by the top 3 students does not contain a girl, then the student with the lowest score in the team will be replaced by the girl with the highest score. However, the team will gain a 10% bonus to the total score if the team contains at least one girl. So the team formation test is to find the team with the highest total score (with bonus if any) among all possible teams of three students with at least one girl? Or among all possible teams of three students? The answer is the latter: the team with the highest total score (with bonus if any) among all possible teams of three students.

## Input

The first line of input contains an integer n, the number of students (3 ≤ n ≤ 100). The following n lines each contain the name of a student, followed by a single character M or F denoting the sex of the student, followed by an integer denoting the score of the student. The name of the student consists of letters and spaces only, and is less than 30 characters. The score is a non-negative integer not exceeding 400.

## Output

There should be exactly 3 lines in the output, each with a name of a student to be selected. The names should be sorted alphabetically.

## Samples

Sample 1 input:
```
7
Chan Andy M 200
Chan Helen F 150
Wong Daniel M 180
Wong Felix M 150
Cheung Joe M 120
Chow Kevin M 100
Lee Maggie F 50
```
Sample 1 output:
```
Chan Andy
Chan Helen
Wong Daniel
```

## Constraints

3 ≤ n ≤ 100; scores are non-negative integers not exceeding 400.

## Notes

The 10% bonus is applied to the team's total whenever the team contains at least one girl; the archived program compares candidate teams exactly (total × 11 for teams with a girl against total × 10 for all-boy teams) over all C(n, 3) trios. In the sample, Andy + Daniel + Helen totals 530, or 583 with the bonus, which beats every other trio. The page does not specify a tie-break when two teams achieve the same bonused total. An earlier-seen version of the page had smaller bounds (n ≤ 10, scores ≤ 200) and did not require the names to be sorted. Footer on the page: "SEARCC 2001 Hong Kong Team Formation Test".

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
