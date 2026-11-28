-- 1
SELECT route_number FROM route WHERE origin = 'Kowloon Tong Station' OR destination = 'Kowloon Tong Station';

-- 2
SELECT SUM(route.fare) FROM trip JOIN route ON route.route_number = trip.route_number WHERE trip.octopus_id = 29579664;

-- 3
SELECT r.route_number FROM route r JOIN stop o ON o.name = r.origin JOIN stop d ON d.name = r.destination WHERE o.district = d.district;

-- 4
SELECT r.route_number FROM route r JOIN stop o ON o.name = r.origin JOIN stop d ON d.name = r.destination WHERE o.district = 'Sha Tin' OR d.district = 'Sha Tin';

-- 5
SELECT route.route_number FROM route LEFT JOIN trip ON trip.route_number = route.route_number AND SUBSTR(trip.boarding_time, 1, 7) = '2023-03' GROUP BY route.route_number HAVING COUNT(trip.route_number) <= 1;
