# Q205 — Operators: Term report

Source: https://judge.hkoi.org/task/Q205 · Checker: Column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Get the name of the subject and the weighted mark. The weighted mark is computed as 20% of the first test, 20% of the second test and 60% of the final exam.
2. Get the name of the subjects with a weighted mark of 90 or above.
3. Get the name of the subjects whose final exam mark is greater than both of the test marks.
4. Get the name of the subjects whose test marks differ by more than 10.

## Schema

Table `result` (primary key `name`):

| Column | Type | Meaning |
|---|---|---|
| name | Character | Name of the subject |
| test1 | Real | Marks of the first test |
| test2 | Real | Marks of the second test |
| final | Real | Marks of the final exam |

## Sample data

```
name, test1, test2, final
Mathematics, 84, 92, 91.5
Science, 90, 92, 64
English, 73, 60.5, 90
History, 82, 93, 88.5
ICT, 85.5, 75.5, 80
```

## Expected result (on the sample data)

Statement 1 (name, weighted_mark): Mathematics / 90.1; Science / 74.8; English / 80.7; History / 88.1; ICT / 80.2.

Statement 2 (name): Mathematics.

Statement 3 (name): English.

Statement 4 (name): English; History.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
