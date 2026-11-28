# Q208 — Aggregation: Sports Day (A.M.)

Source: https://judge.hkoi.org/task/Q208 · Checker: Column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find out how many students participated in the 100m event.
2. Find out how many students participated in any event. Each student should be counted once only.
3. Find out how many students finished in 60 seconds or faster in the 400m event.
4. Find out fastest record and average time in the 200m event.

## Schema

Table `record` (primary key `name` + `distance`):

| Column | Type | Meaning |
|---|---|---|
| name | Character | Name of student |
| distance | Integer | Distance of the race event in meters |
| finish_time | Real | Finishing time in seconds |

## Sample data

```
name, distance, finish_time
Chan Tai Man, 100, 13.25
Chan Tai Man, 200, 28.93
Lee Yat Sum, 100, 14.15
Choi Kwun Lok, 400, 59.22
Wong Ka Wai, 100, 13.57
Wong Ka Wai, 400, 60.35
Ng Siu Ki, 200, 28.78
Poon Lok Yin, 200, 30.11
```

## Expected result (on the sample data)

Statement 1 (count): 3.

Statement 2 (count): 6.

Statement 3 (count): 1.

Statement 4 (fastest_time, average_time): 28.78, 29.27.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
