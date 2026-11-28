-- 1
SELECT drink_name, brand_name FROM drink WHERE drink_type = 'Tea' AND price = (SELECT MAX(price) FROM drink WHERE drink_type = 'Tea');

-- 2
SELECT COUNT(*) FROM sales JOIN drink ON drink.drink_id = sales.drink_id WHERE drink.drink_type = 'Water' AND SUBSTR(sales.transaction_date, 1, 4) = '2023';

-- 3
SELECT ROUND(COUNT(*) / 153.0, 4) AS average FROM sales JOIN drink ON drink.drink_id = sales.drink_id WHERE drink.drink_type = 'Soda' AND sales.transaction_date BETWEEN '2023-05-01' AND '2023-09-30';

-- 4
SELECT drink.drink_name FROM sales JOIN drink ON drink.drink_id = sales.drink_id WHERE drink.brand_name = 'Best Taste' GROUP BY drink.drink_id, drink.drink_name HAVING COUNT(*) >= 5;

-- 5
SELECT (SELECT SUM(drink.price) FROM sales JOIN drink ON drink.drink_id = sales.drink_id WHERE SUBSTR(sales.transaction_date, 1, 7) = '2023-08') - (SELECT SUM(drink.price) FROM sales JOIN drink ON drink.drink_id = sales.drink_id WHERE SUBSTR(sales.transaction_date, 1, 7) = '2023-07') AS sales_increase;
