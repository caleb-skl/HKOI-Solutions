-- 1
SELECT tour_package.name FROM tour_package JOIN destination ON destination.dest_id = tour_package.dest_id WHERE destination.city = 'Paris' ORDER BY tour_package.name ASC;

-- 2
SELECT tour_package.name, COUNT(booking.booking_id) AS num_bookings FROM tour_package LEFT JOIN booking ON booking.tour_id = tour_package.tour_id GROUP BY tour_package.tour_id, tour_package.name ORDER BY num_bookings DESC, tour_package.name ASC;

-- 3
SELECT DISTINCT customer.name FROM customer JOIN booking ON booking.cust_id = customer.cust_id JOIN tour_package ON tour_package.tour_id = booking.tour_id WHERE tour_package.name LIKE 'Luxury%' AND SUBSTR(booking.booking_date, 1, 4) = '2023';

-- 4
SELECT destination.city FROM destination JOIN tour_package ON tour_package.dest_id = destination.dest_id JOIN booking ON booking.tour_id = tour_package.tour_id GROUP BY destination.city HAVING SUM(tour_package.price) > 10000;
