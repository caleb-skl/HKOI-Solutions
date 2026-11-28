# Q501 — Vending machine

Source: https://judge.hkoi.org/task/Q501 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 5 SQL statements:

1. What is the name and brand of the most expensive tea product?
2. How many bottles of water were sold in 2023?
3. You are wondering whether people drink more soda during summer. What is the average daily sales in quantity for soda products between 2023-05-01 and 2023-09-30 inclusive? Hint: There are 153 days.
4. Which drinks under the brand Best Taste were purchased at least 5 times?
5. How much did the total sales amount in terms of dollars increase in August 2023 compared to July 2023?

## Schema

Table `sales` (primary key `transaction_id`): transaction_id (Integer), transaction_date (Date), drink_id (Integer, foreign key).

Table `drink` (primary key `drink_id`): drink_id (Integer), drink_name (Character), brand_name (Character), price (Real), drink_type (Character — Water, Soda, Juice or Tea).

## Sample data

```
sales (transaction_id, transaction_date, drink_id) — the page shows rows 17-30 only:
17, 2022-11-20, 5
18, 2022-12-05, 6
19, 2022-12-22, 2
20, 2022-12-31, 4
21, 2023-01-25, 1
22, 2023-02-10, 2
23, 2023-04-15, 3
24, 2023-05-01, 1
25, 2023-06-18, 2
26, 2023-07-03, 4
27, 2023-07-20, 5
28, 2023-08-05, 6
29, 2023-08-22, 2
30, 2023-08-27, 2

drink (drink_id, drink_name, brand_name, price, drink_type):
1, Green Tea, Happy, 9.5, Tea
2, Lemon Cola, Best Taste, 12, Soda
3, Pure Water 400ml, Happy, 7, Water
4, 1% Orange, Best Taste, 11, Juice
5, Black Tea, Happy, 8.5, Tea
6, Pure Water 600ml, Happy, 8, Water
7, Unsweetened Oolong, Best Taste, 10, Tea
```

## Expected result (on the sample data)

Statement 1 (drink_name, brand_name): Unsweetened Oolong / Best Taste.

Statement 2 (COUNT(*)): 2.

Statement 3 (average): 0.0196 (3 soda sales / 153 days, rounded to 4 decimal places as shown on the page).

Statement 4 (drink_name): Lemon Cola (sold 5 times).

Statement 5 (sales_increase): 12.5 (August total 32 − July total 19.5).

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
