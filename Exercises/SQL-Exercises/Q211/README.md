# Q211 — Operators: Mark Six

Source: https://judge.hkoi.org/task/Q211 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Assume that the 6 Drawn Numbers are 4, 16, 28, 30, 45, 47. Retrieve the ticket IDs that wins the first prize.
2. Retrieve the ticket IDs that the 6 chosen numbers are consecutive numbers (e.g. 5, 6, 7, 8, 9, 10).
3. Retrieve the ticket IDs that the color of the ball of the smallest chosen number is blue. The blue balls are: 3, 4, 9, 10, 14, 15, 20, 25, 26, 31, 36, 37, 41, 42, 47, 48.
4. Assume that the Extra Number is 36. Retrieve the ticket IDs that successfully pick the Extra Number.

## Schema

Table `ticket` (primary key `id`): each row stores a ticket's 6 chosen numbers from smallest to largest.

| Column | Type | Meaning |
|---|---|---|
| id | Integer | Ticket ID |
| first_number | Integer | First number (smallest) |
| second_number | Integer | Second number |
| third_number | Integer | Third number |
| fourth_number | Integer | Fourth number |
| fifth_number | Integer | Fifth number |
| sixth_number | Integer | Sixth number (largest) |

## Sample data

```
id, first_number, second_number, third_number, fourth_number, fifth_number, sixth_number
1, 3, 5, 7, 9, 11, 13
2, 6, 8, 10, 12, 14, 16
3, 15, 17, 19, 21, 23, 25
4, 18, 20, 22, 24, 26, 28
5, 4, 16, 28, 30, 45, 47
6, 10, 14, 15, 20, 25, 26
7, 40, 42, 44, 46, 48, 49
8, 1, 2, 3, 4, 5, 6
9, 8, 9, 10, 11, 12, 20
10, 36, 37, 41, 42, 47, 48
```

## Expected result (on the sample data)

Statement 1 (id): 5.

Statement 2 (id): 8.

Statement 3 (id): 1, 3, 5, 6, 10.

Statement 4 (id): 10.

## Notes

This task was also solved directly on the judge on 27 Nov 2026 (SQL, no description added): Accepted, score 100, submission 1916040 — the archived queries are the ones submitted. For Statement 2, six distinct sorted numbers are consecutive exactly when largest − smallest = 5.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
