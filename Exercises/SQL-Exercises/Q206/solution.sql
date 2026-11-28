-- 1
SELECT name, price - cost AS gross_profit FROM cake ORDER BY gross_profit DESC;

-- 2
SELECT name, weight FROM cake ORDER BY weight ASC;

-- 3
SELECT name, price - cost AS gross_profit FROM cake WHERE price - cost >= 20;

-- 4
SELECT name, price * stock AS revenue FROM cake ORDER BY revenue DESC;
