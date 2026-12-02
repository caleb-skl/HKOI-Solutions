# PC23D5 Order Trend

Source: CityU-HKSC group, PC23D5. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC23D5 — SQL task (column names must match; row order: order_date ascending).

## Problem

From `Orders_Q5(order_id, customer_id, order_date, total_amount)` and `Order_Items_Q5(order_item_id, order_id, product_name, quantity, unit_price)`, list the orders whose `order_date` is between 2022-09-01 and 2023-01-31, whose stored `total_amount` is between 200 and 400, and which have at least one item with quantity at least 3; output `order_id, customer_id, order_date, total_amount`. (The amount test uses the stored `total_amount` — in the sample it deliberately differs from the sum of the order's items.)

Sample: only order 1 (2022-10-15, 350, with a quantity-3 Keyboard) qualifies.

## Answer

```sql
SELECT o.order_id, o.customer_id, o.order_date, o.total_amount
FROM Orders_Q5 o
WHERE o.order_date BETWEEN '2022-09-01' AND '2023-01-31'
  AND o.total_amount BETWEEN 200 AND 400
  AND EXISTS (
      SELECT 1
      FROM Order_Items_Q5 i
      WHERE i.order_id = o.order_id AND i.quantity >= 3
  )
ORDER BY o.order_date ASC;
```

The sample has no boundary values, so inclusivity is untested there; SQL `BETWEEN` (inclusive) is the natural reading of "between 2022-09-01 and 2023-01-31" for a date range.

Verification: run in SQLite against the sample data; returns exactly order 1.
