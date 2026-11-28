# Q206 — Order: Cake shop

Source: https://judge.hkoi.org/task/Q206 · Checker: Column names: any; column order: must match; row order: must match

## Problem

Write 4 SQL statements:

1. Get the name and gross profit of all cakes, then sort them by gross profit in descending order. Gross profit is the selling price minus the cost price.
2. Get the name and weight of the all cakes ordered by increasing weight.
3. Get the name and gross profit of all cakes whose gross profit is 20 or above.
4. Get the name and revenue of all cakes, then sort them by revenue in descending order. Revenue is the selling price multiplied by the stock.

## Schema

Table `cake` (primary key `name`):

| Column | Type | Meaning |
|---|---|---|
| name | Character | Name of the cake |
| price | Integer | Selling price in HKD |
| cost | Integer | Cost price in HKD |
| weight | Integer | Weight in grams |
| stock | Integer | Number of cakes in stock |

## Sample data

```
name, price, cost, weight, stock
Black Forest Cake, 49, 15, 1500, 5
New York Cheesecake, 35, 14, 1200, 12
Carrot Cake, 32, 12, 1100, 8
Red Velvet Cake, 38, 19, 1000, 6
Tiramisu Cake, 36, 21, 1300, 10
Lemon Cake, 22, 9, 750, 15
```

## Expected result (on the sample data)

Statement 1 (name, gross_profit, descending): Black Forest Cake / 34; New York Cheesecake / 21; Carrot Cake / 20; Red Velvet Cake / 19; Tiramisu Cake / 15; Lemon Cake / 13.

Statement 2 (name, weight, ascending): Lemon Cake / 750; Red Velvet Cake / 1000; Carrot Cake / 1100; New York Cheesecake / 1200; Tiramisu Cake / 1300; Black Forest Cake / 1500.

Statement 3 (name, gross_profit): Black Forest Cake / 34; Carrot Cake / 20; New York Cheesecake / 21.

Statement 4 (name, revenue, descending): New York Cheesecake / 420; Tiramisu Cake / 360; Lemon Cake / 330; Carrot Cake / 256; Black Forest Cake / 245; Red Velvet Cake / 228.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
