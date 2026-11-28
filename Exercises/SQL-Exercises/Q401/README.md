# Q401 — Subqueries: Flight management

Source: https://judge.hkoi.org/task/Q401 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find the country with the highest number of passengers. The result should include the country and the number of passengers.
2. Find the passengers who have the largest luggage weight in total among all passengers. The result should include the passenger name and total luggage weight.
3. Find the countries where the average ticket price is higher than the average ticket price of HK (Hong Kong). The result should include the country and its average ticket price. (The archived query groups flights by destination_country, which is the reading under which the page's Japan and UK rows arise.)
4. Find all flight routes whose duration is shorter than the flight from HK to Tokyo, and whose ticket price is lower than the ticket price of that flight. The result should include flight number, origin country, destination country, duration, ticket price.

## Schema

Table `flights` (primary key `flight_number`): flight_number (Integer — values look like F001), origin_country (Character), destination_country (Character), duration (Integer, hours), ticket_price (Integer, HKD).

Table `passengers` (primary key `passenger_id`): passenger_id (Integer), name (Character), country (Character), luggage_weight (Integer, kg), flight_number (Integer).

## Sample data

```
flights (flight_number, origin_country, destination_country, duration, ticket_price):
F001, HK, Tokyo, 7, 1500
F002, HK, UK, 5, 1100
F003, Tokyo, HK, 6, 900
F004, UK, Tokyo, 8, 800
F005, UK, Japan, 6, 1200

passengers (passenger_id, name, country, luggage_weight, flight_number):
1, Alice Chen, HK, 20, F001
2, Bob Lee, UK, 25, F002
3, Carol Wong, Japan, 15, F003
4, David Wong, HK, 30, F004
5, Emma Lee, UK, 10, F005
6, Frank Chan, HK, 18, F001
```

## Expected result (on the sample data)

Statement 1 (country, num_passengers): HK / 3 — matches the rule.

Statement 2 (name, total_luggage): the page shows Bob Lee / 51, but on the printed data the largest total is David Wong / 30 (Bob Lee's only entry is 25). The archived query follows the rule and returns David Wong / 30 on this data.

Statement 3 (country, average_price): the page shows Japan / 1200 and UK / 1100. Grouping by destination country, HK's average is 900 and Japan (1200) and UK (1100) qualify — but so does Tokyo (1150), which the page omits. The archived query follows the rule.

Statement 4: the page shows F002 and F005, but F003 (Tokyo → HK, 6 hours, 900) also satisfies duration < 7 and price < 1500, so the archived query returns F002, F003 and F005 on this data.

## Notes

The judge rotates these datasets between loads, and on this page the printed expected results do not all follow from the printed sample data (they appear to have been generated from a different rotation). The archived queries implement the statements exactly as written; each mismatch is flagged in the expected-result section.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
