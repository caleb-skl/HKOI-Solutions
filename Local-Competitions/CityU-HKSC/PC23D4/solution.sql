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
