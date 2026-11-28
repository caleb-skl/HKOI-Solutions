-- 1
SELECT name FROM customer WHERE join_date < '2022-01-01';

-- 2
SELECT AVG(rating) AS average_rating FROM review WHERE product_id = 12345;

-- 3
SELECT COUNT(*) AS count FROM review JOIN product ON product.product_id = review.product_id WHERE product.category = 'Sports Equipment';

-- 4
SELECT DISTINCT product.name FROM product JOIN review ON review.product_id = product.product_id WHERE review.rating = 1;

-- 5
SELECT name FROM product WHERE product_id NOT IN (SELECT product_id FROM review);
