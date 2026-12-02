# PC23D6 Comprehensive Record

Source: CityU-HKSC group, PC23D6. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC23D6 — SQL task (column names must match; row order any).

## Problem

From `Customers_Q6(customer_id, customer_name, city)`, `Orders_Q6(order_id, customer_id, order_date, total_amount)` and `Order_Items_Q6(order_item_id, order_id, product_name, quantity, unit_price)`, list every customer together with their order and item details — columns `customer_name, order_id, order_date, product_name, quantity, unit_price` — including customers who have placed no orders, with NULLs in the order/item columns.

Sample: 9 item rows plus one all-NULL row for Bob Marley, who has no orders.

## Answer

```sql
SELECT c.customer_name, o.order_id, o.order_date,
       i.product_name, i.quantity, i.unit_price
FROM Customers_Q6 c
LEFT JOIN Orders_Q6 o ON o.customer_id = c.customer_id
LEFT JOIN Order_Items_Q6 i ON i.order_id = o.order_id;
```

Verification: run in SQLite against the sample data; returns the 10 expected rows including the Bob Marley NULL row.
