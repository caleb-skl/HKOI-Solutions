-- 1
SELECT visit_date FROM travel_log WHERE city = 'Macau';

-- 2
SELECT DISTINCT CAST(SUBSTR(visit_date, 6, 2) AS INTEGER) AS month FROM travel_log WHERE city = 'Tokyo' AND SUBSTR(visit_date, 1, 4) = '2023';

-- 3
SELECT DISTINCT city FROM travel_log WHERE SUBSTR(visit_date, 1, 7) = '2021-03';

-- 4
SELECT DISTINCT city FROM travel_log WHERE SUBSTR(visit_date, 1, 4) IN ('2016', '2020');
