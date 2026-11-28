-- 1
SELECT name FROM employees e WHERE NOT EXISTS (SELECT 1 FROM training_requirements r WHERE r.department = e.department AND NOT EXISTS (SELECT 1 FROM training_record t WHERE t.employee_id = e.employee_id AND t.training_name = r.training_name AND t.status IN ('Passed', 'Completed')));

-- 2
SELECT name FROM employees e WHERE EXISTS (SELECT 1 FROM training_requirements r WHERE r.department = e.department AND NOT EXISTS (SELECT 1 FROM training_record t WHERE t.employee_id = e.employee_id AND t.training_name = r.training_name AND t.status IN ('Passed', 'Completed')));

-- 3
SELECT employees.name FROM employees JOIN training_record ON training_record.employee_id = employees.employee_id WHERE training_record.training_name = 'Programming' AND training_record.status IN ('Passed', 'Completed');

-- 4
SELECT DISTINCT employees.name FROM employees JOIN training_record ON training_record.employee_id = employees.employee_id WHERE training_record.status IN ('Passed', 'Completed') AND training_record.training_name NOT IN (SELECT training_name FROM training_requirements WHERE department = employees.department);
