# PC23D7 Email Domain

Source: CityU-HKSC group, PC23D7. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC23D7 — SQL task (column order must match: employee_name1, email1, employee_name2, email2; row order any).

## Problem

From `Employees_Q7(employee_id, employee_name, email)`, find all pairs of employees who share the same email domain (the part after the `@`). Each pair is returned once, with the smaller-ID employee first.

Sample: (Chan Tai Man, Wong Ka Wai) on shopnet.com.hk, (Lee Yat Sum, Ma Lin) on gmail.com, (Choi Kwun Lok, Li Fei Fei) on shopnet.com — note shopnet.com.hk and shopnet.com are different domains.

## Answer

```sql
SELECT e1.employee_name AS employee_name1, e1.email AS email1,
       e2.employee_name AS employee_name2, e2.email AS email2
FROM Employees_Q7 e1
JOIN Employees_Q7 e2
  ON e1.employee_id < e2.employee_id
 AND SUBSTR(e1.email, INSTR(e1.email, '@') + 1)
   = SUBSTR(e2.email, INSTR(e2.email, '@') + 1);
```

Verification: run in SQLite against the sample data; returns exactly the three expected pairs.
