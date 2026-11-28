-- 1
SELECT scientist.name, project.title FROM scientist LEFT JOIN project ON project.lead_scientist_id = scientist.scientist_id;

-- 2
SELECT scientist.name FROM scientist LEFT JOIN project ON project.lead_scientist_id = scientist.scientist_id WHERE project.project_id IS NULL;

-- 3
SELECT scientist.name, lab.name FROM scientist LEFT JOIN lab ON lab.city = scientist.city;

-- 4
SELECT scientist.name, project.title, lab.name FROM scientist LEFT JOIN project ON project.lead_scientist_id = scientist.scientist_id LEFT JOIN lab ON lab.lab_id = project.lab_id;
