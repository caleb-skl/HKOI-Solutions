# Q213 — Dates: Travel log

Source: https://judge.hkoi.org/task/Q213 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find out when Tom visited Macau.
2. Find out which distinct months in 2023 did Tom visit Tokyo.
3. Find the distinct cities he visited in March 2021.
4. Find the distinct cities he visited in year 2016 or 2020.

## Schema

Table `travel_log` (no primary key shown):

| Column | Type | Meaning |
|---|---|---|
| city | Character | City visited |
| visit_date | Date | Date of visit (ISO format YYYY-MM-DD) |

## Sample data

```
city, visit_date
New York, 2016-08-15
Tokyo, 2019-04-10
Rome, 2019-06-28
Tokyo, 2020-06-21
London, 2020-10-31
Seoul, 2021-03-28
Singapore, 2021-03-15
Macau, 2021-06-15
Tokyo, 2023-04-15
Macau, 2023-05-31
Tokyo, 2023-07-20
```

## Expected result (on the sample data)

Statement 1 (visit_date): 2021-06-15; 2023-05-31.

Statement 2 (month): 4; 7.

Statement 3 (city): Seoul; Singapore.

Statement 4 (city): London; New York; Tokyo.

## Notes

The archived queries extract the year and month from the ISO date text with SUBSTR, which works on the judge's date storage. Equivalently, SQLite's STRFTIME('%Y', visit_date) / STRFTIME('%m', visit_date), or MySQL's YEAR(visit_date) / MONTH(visit_date), give the same results.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
