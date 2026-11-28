# Q421 — UNION ALL: Sales consolidation

Source: https://judge.hkoi.org/task/Q421 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Combine all sales records from both departments, keeping duplicates. The result should include the sale date and the number of items sold.
2. Combine all sales records from both departments, removing duplicates. The result should include the sale date and the number of items sold.
3. Find sales records that appear in both departments. The result should include the sale date and the number of items sold.
4. Find the total number of sales for each date in the sales table of the two departments combined. The result should include the sale date and the total number of sales.

## Schema

Table `electro_sales` (primary key `sale_id`): sale_id (Integer), sale_date (Date), amount (Integer, number of items sold).

Table `game_sales` (primary key `sale_id`): sale_id (Integer), sale_date (Date), amount (Integer, number of items sold).

## Sample data

```
electro_sales (sale_id, sale_date, amount):
1, 2024-10-25, 2
2, 2024-10-26, 8
3, 2024-10-27, 1
4, 2024-10-28, 12

game_sales (sale_id, sale_date, amount):
1, 2024-10-25, 5
2, 2024-10-26, 8
3, 2024-10-28, 12
```

## Expected result (on the sample data)

Statement 1 (sale_date, amount), UNION ALL — 7 rows: (2024-10-25, 2); (2024-10-26, 8); (2024-10-27, 1); (2024-10-28, 12); (2024-10-25, 5); (2024-10-26, 8); (2024-10-28, 12).

Statement 2, UNION — 5 rows: (2024-10-25, 2); (2024-10-26, 8); (2024-10-27, 1); (2024-10-28, 12); (2024-10-25, 5).

Statement 3, INTERSECT: the page shows only (2024-10-26, 8), but (2024-10-28, 12) also appears in both tables, so the archived query returns both rows on this data.

Statement 4 (sale_date, total_sales): the page shows (2024-10-26, 8), but the combined total for 2024-10-26 is 8 + 8 = 16; the full correct result is (2024-10-25, 7); (2024-10-26, 16); (2024-10-27, 1); (2024-10-28, 24).

## Notes

The judge rotates these datasets between loads, and on this page the printed expected results do not all follow from the printed sample data (they appear to have been generated from a different rotation). The archived queries implement the statements exactly as written; each mismatch is flagged in the expected-result section.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
