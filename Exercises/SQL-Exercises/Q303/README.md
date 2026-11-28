# Q303 — Join: Travel agency

Source: https://judge.hkoi.org/task/Q303 · Checker: column names: any; column order: must match; row order: must match

## Problem

Write 4 SQL statements:

1. List names of all tour packages that go to 'Paris'. Ordered alphabetically by tour name.
2. Create report showing name of every tour package and total number of bookings it has. Tours with zero bookings must be included and show count 0. Order results by number of bookings descending, then by tour name alphabetically.
3. Find names of unique customers who booked a tour package whose name starts with 'Luxury' during the year 2023.
4. Find names of all destination cities where total revenue from all bookings to that city exceeds $10000.

## Schema

Table `customer` (primary key `cust_id`): cust_id (Integer), name (Character).

Table `destination` (primary key `dest_id`): dest_id (Integer), city (Character).

Table `tour_package` (primary key `tour_id`): tour_id (Integer), name (Character), price (Integer), dest_id (Integer, foreign key).

Table `booking` (primary key `booking_id`): booking_id (Integer), tour_id (Integer, foreign key), cust_id (Integer, foreign key), booking_date (Date).

## Sample data

```
customer (cust_id, name):
1, Alice
2, Ben
3, Cathy

destination (dest_id, city):
10, Paris
11, Tokyo
12, Rome

tour_package (tour_id, name, price, dest_id):
101, Parisian Charm, 4000, 10
102, Tokyo Explorer, 5000, 11
103, Luxury Rome, 8000, 12
104, Unbooked Tour, 3000, 10

booking (booking_id, tour_id, cust_id, booking_date):
1, 101, 1, 2023-04-15
2, 102, 2, 2023-05-20
3, 103, 3, 2023-06-25
4, 102, 1, 2023-07-10
5, 101, 1, 2023-07-13
6, 101, 1, 2023-07-16
```

## Expected result (on the sample data)

Statement 1 (name): Parisian Charm; Unbooked Tour.

Statement 2 (name, num_bookings): Parisian Charm / 3; Tokyo Explorer / 2; Luxury Rome / 1; Unbooked Tour / 0.

Statement 3 (name): Cathy.

Statement 4 (city): Paris. (Paris revenue 4000 × 3 = 12000; Tokyo 5000 × 2 = 10000 does not exceed 10000.)

## Notes

The judge rotates this task's dataset between page loads. An earlier variant seen on 28 Nov 2026 used a different schema and questions; the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
