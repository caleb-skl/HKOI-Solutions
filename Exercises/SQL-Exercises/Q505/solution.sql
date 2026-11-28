-- 1
SELECT name, venue FROM event WHERE event_date BETWEEN '2023-12-01' AND '2023-12-31';

-- 2
SELECT DISTINCT customer.email FROM customer JOIN ticket ON ticket.customer_id = customer.customer_id JOIN event ON event.event_id = ticket.event_id WHERE event.name = 'Grand Music Festival';

-- 3
SELECT SUM(ticket.price) AS total_revenue FROM ticket JOIN event ON event.event_id = ticket.event_id WHERE event.name = 'Grand Music Festival';

-- 4
SELECT name FROM customer WHERE customer_id IN (SELECT ticket.customer_id FROM ticket JOIN event ON event.event_id = ticket.event_id WHERE event.name = 'Grand Music Festival') AND customer_id NOT IN (SELECT ticket.customer_id FROM ticket JOIN event ON event.event_id = ticket.event_id WHERE event.name = 'Winter Art Fair');

-- 5
SELECT event.name FROM event JOIN ticket ON ticket.event_id = event.event_id GROUP BY event.event_id, event.name HAVING COUNT(*) = (SELECT MAX(cnt) FROM (SELECT COUNT(*) AS cnt FROM ticket GROUP BY event_id));
