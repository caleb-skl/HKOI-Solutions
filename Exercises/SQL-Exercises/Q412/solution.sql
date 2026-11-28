-- 1
SELECT model_name, price FROM cars WHERE brand = 'Prestige' AND price < ANY (SELECT price FROM cars WHERE brand = 'Voyager');

-- 2
SELECT model_name, price FROM cars WHERE brand = 'Prestige' AND price > ANY (SELECT price FROM cars WHERE brand = 'Voyager');

-- 3
SELECT model_name, seats FROM cars WHERE brand = 'Prestige' AND seats > ANY (SELECT seats FROM cars WHERE brand = 'Voyager');

-- 4
SELECT model_name, seats FROM cars WHERE brand = 'Prestige' AND seats NOT IN (SELECT seats FROM cars WHERE brand = 'Voyager');
