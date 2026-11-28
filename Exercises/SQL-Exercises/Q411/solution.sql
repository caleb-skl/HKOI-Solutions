-- 1
SELECT product_name, price FROM products p WHERE price < ANY (SELECT price FROM competitor_products c WHERE c.competitor_name = 'TechWorld' AND c.category = p.category);

-- 2
SELECT product_name, price FROM products p WHERE price > ANY (SELECT price FROM competitor_products c WHERE c.competitor_name = 'TechWorld' AND c.category = p.category);

-- 3
SELECT product_name, price FROM products p WHERE price < ALL (SELECT price FROM competitor_products c WHERE c.competitor_name = 'TechWorld' AND c.category = p.category);

-- 4
SELECT product_name, price FROM products p WHERE price > ALL (SELECT price FROM competitor_products c WHERE c.competitor_name = 'TechWorld' AND c.category = p.category);
