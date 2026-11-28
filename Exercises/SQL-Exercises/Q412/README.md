# Q412 — ALL: Car model comparisons

Source: https://judge.hkoi.org/task/Q412 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find Prestige car models that are cheaper than any Voyager car model. The result should include the model name and price.
2. Find Prestige car models that are more expensive than any Voyager car model. The result should include the model name and price.
3. Find Prestige car models with more seats than any Voyager car model. The result should include the model name and number of seats.
4. Find Prestige car models whose number of seats is not equal to any Voyager car model. The result should include the model name and number of seats.

## Schema

Table `cars` (primary key `car_id`): car_id (Integer), model_name (Character), brand (Character), price (Integer, USD), seats (Integer).

## Sample data

```
cars (car_id, model_name, brand, price, seats):
1, Prestige P1, Prestige, 18000, 5
2, Prestige P2, Prestige, 22000, 5
3, Prestige P3, Prestige, 15000, 4
4, Prestige P4, Prestige, 25000, 7
5, Voyager V1, Voyager, 20000, 7
6, Voyager V2, Voyager, 15000, 5
```

## Expected result (on the sample data)

Statement 1 (model_name, price): Prestige P1 / 18000; Prestige P3 / 15000.

Statement 2: Prestige P1 / 18000; Prestige P2 / 22000; Prestige P4 / 25000.

Statement 3 (model_name, seats): Prestige P4 / 7. ("More seats than any" = more than at least one Voyager, i.e. more than the Voyager minimum of 5.)

Statement 4 (model_name, seats): Prestige P3 / 4. NOTE: as worded, "not equal to any" (<> ANY) would be true for every Prestige model, because each differs from at least one Voyager seat count (5 and 7). The page's expected result lists only P3 — the seat count absent from the Voyager set — which is <> ALL / NOT IN semantics; the archived query follows the expected semantics and flags the wording.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
