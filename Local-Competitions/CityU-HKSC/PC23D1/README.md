# PC23D1 Canvas

Source: CityU-HKSC group, PC23D1. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC23D1 — SQL task (column order must match; row order any).

## Problem

The table `Login_Q1(StudentID, LoginTime)` records student logins (primary key `StudentID + LoginTime`). Find the students who logged in every day during the revision week 2023-04-17 to 2023-04-22 inclusive (six days), returning their `StudentID`s. (The statement's first sentence mentions "the number of students", but it then asks to "find those students" and the expected result lists IDs, so IDs are returned.)

Sample: student 1 logged in on all six days (plus 2023-04-15, outside the window); student 2 only on 17, 18 and 22 → expected result is just `1`.

## Answer

```sql
SELECT StudentID
FROM Login_Q1
WHERE LoginTime BETWEEN '2023-04-17' AND '2023-04-22'
GROUP BY StudentID
HAVING COUNT(DISTINCT LoginTime) = 6;
```

Verification: run in SQLite against the sample data; returns exactly `1`.
