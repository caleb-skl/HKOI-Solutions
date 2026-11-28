# Q403 — Subqueries: Employee skill training

Source: https://judge.hkoi.org/task/Q403 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find employees who have completed all the required trainings for their department. The result should include the employee name.
2. Find employees who have NOT completed at least one of the required trainings for their department. The result should include the employee name.
3. Find employees who have passed the Programming training. The result should include the employee name.
4. Find employees who have passed at least one training that is not required for their department. The result should include the employee name.

## Schema

Table `employees` (primary key `employee_id`): employee_id (Integer), name (Character), department (Character).

Table `training_requirements` (primary key `requirement_id`): requirement_id (Integer), department (Character), training_name (Character).

Table `training_record` (primary key `record_id`): record_id (Integer), employee_id (Integer), training_name (Character), status (Character — the schema text says "Completed" or "Failed", but the sample data uses "Passed" / "Failed"; the archived queries accept both success spellings).

## Sample data

```
employees (employee_id, name, department):
1, Alice Chen, HR
2, Bob Lee, HR
3, Carol Wong, HR
4, David Wong, IT
5, Emma Chen, IT
6, Frank Chan, Finance

training_requirements (requirement_id, department, training_name):
1, HR, Communication
2, HR, Leadership
3, IT, Programming
4, IT, Database
5, Finance, Accounting
6, Finance, Finance

training_record (record_id, employee_id, training_name, status):
1, 1, Communication, Passed
2, 1, Leadership, Passed
3, 2, Communication, Passed
4, 2, Leadership, Failed
5, 3, Communication, Passed
6, 3, Leadership, Passed
7, 4, Programming, Passed
8, 4, Database, Passed
9, 5, Programming, Passed
10, 5, Database, Failed
11, 6, Accounting, Passed
12, 6, Finance, Passed
```

## Expected result (on the sample data)

Statement 1 (name): Alice Chen; Carol Wong; David Wong; Frank Chan — matches the rule.

Statement 2 (name): Bob Lee; Emma Chen — matches the rule.

Statement 3 (name): David Wong; Emma Chen — matches the rule.

Statement 4 (name): the page lists David Wong and Emma Chen, but on the printed data no employee has passed a training outside their own department's requirements (both are IT, and Programming and Database are both IT requirements), so the archived query returns no one on this data.

## Notes

The judge rotates these datasets between loads, and on this page the printed expected results do not all follow from the printed sample data (they appear to have been generated from a different rotation). The archived queries implement the statements exactly as written; each mismatch is flagged in the expected-result section.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
