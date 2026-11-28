-- 1
SELECT name, department FROM employees;

-- 2
SELECT name FROM employees WHERE employee_id = 102;

-- 3
SELECT e.name AS employee_name, m.name AS manager_name FROM employees e JOIN employees m ON e.manager_id = m.employee_id;

-- 4
SELECT e.name FROM employees e JOIN employees m ON e.manager_id = m.employee_id WHERE m.name = 'Jennifer Lee';

-- 5
SELECT e.name FROM employees e JOIN employees m ON e.manager_id = m.employee_id JOIN employees g ON m.manager_id = g.employee_id WHERE g.name = 'David Wilson';
