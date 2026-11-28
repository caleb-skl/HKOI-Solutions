# Q207 — Order: Hotel reservation

Source: https://judge.hkoi.org/task/Q207 · Checker: Column names: any; column order: must match; row order: must match

## Problem

Write 4 SQL statements:

1. You are looking for a twin room in a luxury 5-star hotel. Get the name and nightly price of a twin room of all hotels that offer a twin room and are 5-star hotels. Order them by the nightly price of a twin room in decreasing order.
2. You are planning to book 2 double rooms for 3 nights. Get the name and total cost of all hotels that offer double rooms. Order them by total cost in ascending order. The total cost is the nightly price of a double room multiplied by 2 and then by 3.
3. Get the name and star rating of all hotels. Order them by star rating in decreasing order, and then by name in ascending alphabetical order.
4. Get the name and cost per star of all hotels that offer double rooms. Order them by cost per star in ascending order, and then by star rating in decreasing order. Cost per star is the nightly cost of a double room divided by the star rating.

## Schema

Table `hotel` (primary key `name`):

| Column | Type | Meaning |
|---|---|---|
| name | Character | Name of the hotel |
| stars | Integer | Star rating of the hotel |
| price_double | Integer (nullable) | Nightly price of a double room in HKD |
| price_twin | Integer (nullable) | Nightly price of a twin room in HKD |

## Sample data

```
name, stars, price_double, price_twin
Grand Namba Hotel, 4, 1600, NULL
Tennoji Budget Hotel, 3, NULL, 900
Shinsaibashi Palace Hotel, 5, 2000, 2100
Dotonbori Suites, 4, 1800, 1700
Umeda Comfort Inn, 3, 1300, NULL
Nipponbashi Modern Hotel, 5, 1400, 1300
```

## Expected result (on the sample data)

Statement 1 (name, price_twin, descending): Shinsaibashi Palace Hotel / 2100; Nipponbashi Modern Hotel / 1300.

Statement 2 (name, total_cost, ascending): Umeda Comfort Inn / 7800; Nipponbashi Modern Hotel / 8400; Grand Namba Hotel / 9600; Dotonbori Suites / 10800; Shinsaibashi Palace Hotel / 12000.

Statement 3 (name, stars; stars descending, then name ascending): Nipponbashi Modern Hotel / 5; Shinsaibashi Palace Hotel / 5; Dotonbori Suites / 4; Grand Namba Hotel / 4; Tennoji Budget Hotel / 3; Umeda Comfort Inn / 3.

Statement 4 (name, cost_per_star; cost per star ascending, then stars descending): Nipponbashi Modern Hotel / 280; Shinsaibashi Palace Hotel / 400; Grand Namba Hotel / 400; Umeda Comfort Inn / 433.33; Dotonbori Suites / 450.

## Notes

An earlier load of this page (28 Nov 2026) showed a different dataset with price_single/price_double columns and different questions; the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
