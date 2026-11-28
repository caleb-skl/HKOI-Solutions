# Q312 — Self Join: Employee reporting chain

Source: https://judge.hkoi.org/task/Q312 · Checker: column names: must match; column order: must match; row order: any

## Problem

Write 5 SQL statements:

1. List the names and departments of all employees.
2. Find the name of the employee with employee number 102.
3. For each employee who has a manager, list their name and the name of their direct manager. Use the column aliases employee_name and manager_name.
4. Find the names of all employees who report directly to 'Jennifer Lee'.
5. Find the names of all employees whose manager's manager is 'David Wilson'.

## Schema

Table `employees` (primary key `employee_id`): employee_id (Integer), name (Character), department (Character), manager_id (Integer, nullable, foreign key to employees.employee_id; NULL if no manager).

## Sample data

```
employees (employee_id, name, department, manager_id):
101, David Wilson, Executive, NULL
102, Jennifer Lee, Marketing, 101
103, John Smith, Marketing, 102
104, Percy Wong, Engineering, 101
105, Tony Wong, Engineering, 104
```

## Expected result (on the sample data)

Statement 1 (name, department): David Wilson / Executive; Jennifer Lee / Marketing; John Smith / Marketing; Percy Wong / Engineering; Tony Wong / Engineering.

Statement 2 (name): Jennifer Lee.

Statement 3 (employee_name, manager_name): Jennifer Lee / David Wilson; John Smith / Jennifer Lee; Percy Wong / David Wilson; Tony Wong / Percy Wong.

Statement 4 (name): John Smith.

Statement 5 (name): John Smith; Tony Wong.

## Notes

The judge rotates this task's dataset between page loads. An earlier variant seen on 28 Nov 2026 used a different schema and questions; the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
