-- 1
SELECT district, AVG(monthly_rent) AS average_rent FROM flats GROUP BY district;

-- 2
SELECT preferred_district AS district FROM tenants WHERE max_budget > 10000 UNION SELECT district FROM flats WHERE monthly_rent > 12000;

-- 3
SELECT district FROM flats GROUP BY district HAVING AVG(monthly_rent) < 15000 UNION SELECT preferred_district FROM tenants GROUP BY preferred_district HAVING AVG(max_budget) < 15000;

-- 4
SELECT tenants.name, flats.address FROM tenants LEFT JOIN flats ON flats.district = tenants.preferred_district AND tenants.max_budget >= flats.monthly_rent UNION ALL SELECT NULL, flats.address FROM flats WHERE NOT EXISTS (SELECT 1 FROM tenants WHERE tenants.preferred_district = flats.district AND tenants.max_budget >= flats.monthly_rent);
