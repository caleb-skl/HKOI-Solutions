-- 1
SELECT name, price_twin FROM hotel WHERE price_twin IS NOT NULL AND stars = 5 ORDER BY price_twin DESC;

-- 2
SELECT name, price_double * 2 * 3 AS total_cost FROM hotel WHERE price_double IS NOT NULL ORDER BY total_cost ASC;

-- 3
SELECT name, stars FROM hotel ORDER BY stars DESC, name ASC;

-- 4
SELECT name, ROUND(price_double * 1.0 / stars, 2) AS cost_per_star FROM hotel WHERE price_double IS NOT NULL ORDER BY cost_per_star ASC, stars DESC;
