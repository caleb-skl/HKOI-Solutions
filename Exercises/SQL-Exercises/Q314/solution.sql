-- 1
SELECT name, price FROM drinks WHERE name LIKE '%Juice';

-- 2
SELECT name FROM main_courses WHERE price IN (SELECT price FROM drinks);

-- 3
SELECT m.name, d.name FROM main_courses m CROSS JOIN drinks d WHERE m.price = d.price;

-- 4
SELECT m.name, d.name, m.price + d.price AS total_price FROM main_courses m CROSS JOIN drinks d WHERE m.price + d.price <= 100 ORDER BY total_price ASC;
