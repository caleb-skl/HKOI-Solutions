-- 1
SELECT model, cpu_name FROM computer WHERE ssd > hdd;

-- 2
SELECT model, cpu_name FROM computer WHERE ssd + hdd BETWEEN 512 AND 1024;

-- 3
SELECT model, cpu_name FROM computer WHERE cpu_name LIKE 'Intel%' OR cpu_name LIKE 'AMD%';

-- 4
SELECT model, cpu_name FROM computer WHERE (cpu_name LIKE 'Intel%' OR cpu_name LIKE 'AMD%') AND cores >= 8;
