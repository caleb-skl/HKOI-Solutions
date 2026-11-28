# Q314 — CROSS JOIN: Restaurant combos

Source: https://judge.hkoi.org/task/Q314 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. List the name and price of all drinks that are juices (their name ends with "Juice").
2. List the main course(s) that have the same price as a drink.
3. List the main course(s) and drink(s) that have the same price.
4. List all combinations of main course and drink that have a total price of $100 or less. Order the results by total price in ascending order.

## Schema

Table `main_courses` (no key shown): name (Character), price (Real).

Table `drinks` (no key shown): name (Character), price (Real).

## Sample data

```
main_courses (name, price):
Cheeseburger, 35
Fish Fillet, 30
Fried Chicken, 25

drinks (name, price):
Coca-Cola, 15
Orange Juice, 20
Coffee, 30
Apple Juice, 20
```

## Expected result (on the sample data)

Statement 1 (name, price): Orange Juice / 20; Apple Juice / 20.

Statement 2 (name): Fish Fillet — the only main course whose price (30) equals a drink's price (Coffee). NOTE: the page's expected result shows "Cheeseburger" (price 35, which matches no drink); that appears to be an error on the page, and the archived query follows the stated rule.

Statement 3 (name, name): Fish Fillet / Coffee.

Statement 4 (name, name, total_price), ascending: Fried Chicken / Coca-Cola / 40; Fried Chicken / Orange Juice / 45; Fried Chicken / Apple Juice / 45; Fish Fillet / Coca-Cola / 45; Cheeseburger / Coca-Cola / 50; Fish Fillet / Orange Juice / 50; Fish Fillet / Apple Juice / 50; Fried Chicken / Coffee / 55; Cheeseburger / Orange Juice / 55; Cheeseburger / Apple Juice / 55; Fish Fillet / Coffee / 60; Cheeseburger / Coffee / 65. (The page's own listing puts the 60 row before the two 55 rows, out of order; the archived query orders strictly by total_price.)

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
