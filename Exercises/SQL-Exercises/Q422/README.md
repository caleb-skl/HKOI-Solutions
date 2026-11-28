# Q422 — Outer Join: Apartment rentals

Source: https://judge.hkoi.org/task/Q422 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find the average monthly rent for each district. The result should include only districts that have flats available for rent. The result should include the district and the average rent.
2. Find the names of districts that have at least one tenant with a budget over 10000, OR at least one flat with a rent over 12000. Each district should only appear once.
3. Find the names of districts where either the average flat rent is less than 15000, OR the average tenant budget is less than 15000. Each district should only appear once.
4. Create a comprehensive matching report showing tenant names alongside flat addresses where the tenant's preferred district matches the flat's district. The report must also include tenants without a matching flat and flats without a matching tenant. From the matched pairs, exclude any where the tenant's budget is less than the flat's monthly rent. The result should include the tenant name and the flat address.

## Schema

Table `flats` (primary key `flat_id`): flat_id (Integer), address (Character), district (Character), monthly_rent (Integer, HKD).

Table `tenants` (primary key `tenant_id`): tenant_id (Integer), name (Character), preferred_district (Character), max_budget (Integer, HKD).

## Sample data

```
flats (flat_id, address, district, monthly_rent):
1, 123 Nathan Road, Yau Tsim Mong, 18000
2, 456 Castle Peak Road, Tsuen Wan, 14000
3, 789 King's Road, Eastern, 22000

tenants (tenant_id, name, preferred_district, max_budget):
101, Peter Chan, Tsuen Wan, 15000
102, Mary Lee, Yau Tsim Mong, 16000
103, David Wong, Sha Tin, 20000
```

## Expected result (on the sample data)

Statement 1 (district, average_rent): Eastern / 22000; Tsuen Wan / 14000; Yau Tsim Mong / 18000.

Statement 2 (district): Eastern; Sha Tin; Tsuen Wan; Yau Tsim Mong.

Statement 3 (district): Tsuen Wan.

Statement 4 (name, address): Peter Chan / 456 Castle Peak Road; David Wong / NULL; Mary Lee / NULL; NULL / 123 Nathan Road; NULL / 789 King's Road. (The budget exclusion applies only to matched pairs: Mary Lee's budget 16000 is below the Yau Tsim Mong rent 18000, so she appears unmatched and the flat appears unmatched.)

## Notes

Statement 4 is a FULL OUTER JOIN with the budget condition applied to the matching; it is written as a LEFT JOIN plus an anti-join UNION ALL because MySQL has no FULL OUTER JOIN (SQLite 3.39+ does). Only Peter Chan forms a valid matched pair on the sample data.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
