-- 1
SELECT country, COUNT(*) AS num_passengers FROM passengers GROUP BY country ORDER BY num_passengers DESC LIMIT 1;

-- 2
SELECT name, SUM(luggage_weight) AS total_luggage FROM passengers GROUP BY name HAVING SUM(luggage_weight) = (SELECT MAX(total) FROM (SELECT SUM(luggage_weight) AS total FROM passengers GROUP BY name));

-- 3
SELECT destination_country AS country, AVG(ticket_price) AS average_price FROM flights GROUP BY destination_country HAVING AVG(ticket_price) > (SELECT AVG(ticket_price) FROM flights WHERE destination_country = 'HK');

-- 4
SELECT flight_number, origin_country, destination_country, duration, ticket_price FROM flights WHERE duration < (SELECT duration FROM flights WHERE origin_country = 'HK' AND destination_country = 'Tokyo') AND ticket_price < (SELECT ticket_price FROM flights WHERE origin_country = 'HK' AND destination_country = 'Tokyo');
