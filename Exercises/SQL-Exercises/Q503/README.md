# Q503 — Online shop product reviews

Source: https://judge.hkoi.org/task/Q503 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 5 SQL statements:

1. Find the names of all customers who joined before the year 2022.
2. Calculate the average rating for the product with product_id 12345. If there are no reviews, it should return NULL.
3. Find the total number of reviews received for the category Sports Equipment.
4. Find the names of products that have at least one review with a rating of 1. Each product name should only appear once.
5. Find the names of products that have never been reviewed.

## Schema

Table `product` (primary key `product_id`): product_id (Integer), name (Character), category (Character), price (Real).

Table `customer` (primary key `customer_id`): customer_id (Integer), name (Character), join_date (Date).

Table `review` (primary key `review_id`): review_id (Integer), product_id (Integer, foreign key), customer_id (Integer, foreign key), rating (Integer, 1 to 5), review_date (Date).

## Sample data

```
product (product_id, name, category, price):
12345, Advanced SQL, Books, 49.99
67890, Yoga Mat, Sports Equipment, 24.99
11111, Basketball, Sports Equipment, 19.99
22222, Summer T-Shirt, Clothing, 45.5
33333, Scented Candle, Home Goods, 29.99

customer (customer_id, name, join_date):
101, Alice, 2021-05-20
102, Ben, 2020-11-10
103, Cathy, 2022-02-15

review (review_id, product_id, customer_id, rating, review_date):
1, 12345, 101, 5, 2022-01-10
2, 12345, 103, 4, 2022-03-01
3, 67890, 101, 4, 2021-06-15
4, 67890, 102, 5, 2021-07-01
5, 11111, 103, 3, 2022-04-05
6, 22222, 102, 1, 2022-05-20
```

## Expected result (on the sample data)

Statement 1 (name): Alice; Ben.

Statement 2 (average_rating): 4.5.

Statement 3 (count): 3.

Statement 4 (name): Summer T-Shirt.

Statement 5 (name): Scented Candle.

## Notes

The judge rotates this task's sample dataset between page loads. An earlier dataset seen on 28 Nov 2026 gave different sample rows and expected results; the statement wording and schema were identical. The version archived here is the one that repeated on consecutive loads. For Statement 2, AVG over zero reviews is NULL, as required.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
