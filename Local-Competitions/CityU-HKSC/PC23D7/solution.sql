SELECT e1.employee_name AS employee_name1, e1.email AS email1,
       e2.employee_name AS employee_name2, e2.email AS email2
FROM Employees_Q7 e1
JOIN Employees_Q7 e2
  ON e1.employee_id < e2.employee_id
 AND SUBSTR(e1.email, INSTR(e1.email, '@') + 1)
   = SUBSTR(e2.email, INSTR(e2.email, '@') + 1);
