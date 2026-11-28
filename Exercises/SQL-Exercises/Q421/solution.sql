-- 1
SELECT sale_date, amount FROM electro_sales UNION ALL SELECT sale_date, amount FROM game_sales;

-- 2
SELECT sale_date, amount FROM electro_sales UNION SELECT sale_date, amount FROM game_sales;

-- 3
SELECT sale_date, amount FROM electro_sales INTERSECT SELECT sale_date, amount FROM game_sales;

-- 4
SELECT sale_date, SUM(amount) AS total_sales FROM (SELECT sale_date, amount FROM electro_sales UNION ALL SELECT sale_date, amount FROM game_sales) GROUP BY sale_date;
