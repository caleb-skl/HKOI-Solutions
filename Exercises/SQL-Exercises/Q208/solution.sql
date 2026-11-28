-- 1
SELECT COUNT(*) FROM record WHERE distance = 100;

-- 2
SELECT COUNT(DISTINCT name) FROM record;

-- 3
SELECT COUNT(*) FROM record WHERE distance = 400 AND finish_time <= 60;

-- 4
SELECT MIN(finish_time) AS fastest_time, ROUND(AVG(finish_time), 2) AS average_time FROM record WHERE distance = 200;
