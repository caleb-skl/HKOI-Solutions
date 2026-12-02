SELECT c.customer_name, o.order_id, o.order_date,
       i.product_name, i.quantity, i.unit_price
FROM Customers_Q6 c
LEFT JOIN Orders_Q6 o ON o.customer_id = c.customer_id
LEFT JOIN Order_Items_Q6 i ON i.order_id = o.order_id;
