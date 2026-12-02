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
