# Q411 — ANY: Competitive pricing

Source: https://judge.hkoi.org/task/Q411 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find products that are cheaper than any product from TechWorld in the same category. The result should include the product name and price.
2. Find products that are more expensive than any product from TechWorld in the same category. The result should include the product name and price.
3. Find products that are cheaper than all products from TechWorld in the same category. The result should include the product name and price.
4. Find products that are more expensive than all products from TechWorld in the same category. The result should include the product name and price.

## Schema

Table `products` (primary key `product_id`): product_id (Integer), product_name (Character), category (Character), price (Integer, USD).

Table `competitor_products` (primary key `competitor_id`): competitor_id (Integer), product_name (Character), category (Character), price (Integer, USD), competitor_name (Character).

## Sample data

```
products (product_id, product_name, category, price):
1, TechPro Laptop, Laptop, 899
2, UltraBook, Laptop, 1299
3, SmartPhone X, Phone, 699
4, Galaxy Phone, Phone, 999
5, TabletPro, Tablet, 499

competitor_products (competitor_id, product_name, category, price, competitor_name):
1, Competitor Laptop A, Laptop, 799, TechWorld
2, Competitor Laptop B, Laptop, 1299, TechWorld
3, Competitor Phone A, Phone, 799, TechWorld
4, Competitor Phone B, Phone, 599, TechWorld
5, Competitor Tablet A, Tablet, 699, TechWorld
6, Competitor Tablet B, Tablet, 999, TechWorld
```

## Expected result (on the sample data)

Statement 1 (product_name, price): TechPro Laptop / 899; SmartPhone X / 699; TabletPro / 499.

Statement 2: TechPro Laptop / 899; UltraBook / 1299; SmartPhone X / 699; Galaxy Phone / 999.

Statement 3: TabletPro / 499.

Statement 4: Galaxy Phone / 999.

## Notes

"Cheaper than any" means cheaper than at least one (equivalently, below the maximum); "more expensive than any" means above at least one (above the minimum). The competitor table as displayed also shows a sixth row (Competitor Tablet B, 999); the expected results are the same with or without it.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
