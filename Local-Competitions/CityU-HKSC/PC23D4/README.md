# PC23D4 Global Preference

Source: CityU-HKSC group, PC23D4. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC23D4 — SQL task (column names must match; row order: country alphabetical).

## Problem

From `Customers_Q4(customer_id, customer_name, country)`, `Orders_Q4(order_id, customer_id, order_date, total_amount)` and `Order_Items_Q4(order_item_id, order_id, product_name, quantity, unit_price)`, find for each country the most popular product and its sales quantity, outputting `country, product_name, quantity`. Each country is guaranteed a unique winner.

**Reading.** The statement says "the product with the highest number of customer orders", but the Japan sample proves the ranking is by summed `quantity`: by order count, Japan's Apple, Banana and Orange tie at one order each (contradicting the uniqueness guarantee), while by quantity Banana (3) beats Apple (2) and Orange (1), matching the expected result. The query therefore ranks by `SUM(quantity)`.

Sample: (China, Apple, 7), (Japan, Banana, 3).

## Answer

```sql
SELECT country, product_name, quantity
FROM (
    SELECT c.country AS country,
           i.product_name AS product_name,
           SUM(i.quantity) AS quantity,
           RANK() OVER (PARTITION BY c.country
                        ORDER BY SUM(i.quantity) DESC) AS rnk
    FROM Customers_Q4 c
    JOIN Orders_Q4 o ON o.customer_id = c.customer_id
    JOIN Order_Items_Q4 i ON i.order_id = o.order_id
    GROUP BY c.country, i.product_name
) t
WHERE rnk = 1
ORDER BY country ASC;
```

Verification: run in SQLite against the sample data; returns exactly the two expected rows.
