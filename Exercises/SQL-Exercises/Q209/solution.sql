-- 1
SELECT event_name, COUNT(*) FROM relay_record GROUP BY event_name;

-- 2
SELECT event_name, COUNT(*) - COUNT(finish_time) FROM relay_record GROUP BY event_name;

-- 3
SELECT event_name, MIN(finish_time), MAX(finish_time), ROUND(AVG(finish_time), 2) FROM relay_record GROUP BY event_name;

-- 4
SELECT event_name, SUM(finish_time) FROM relay_record GROUP BY event_name HAVING COUNT(finish_time) >= 3;
