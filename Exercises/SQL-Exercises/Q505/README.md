# Q505 — Event ticketing system

Source: https://judge.hkoi.org/task/Q505 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 5 SQL statements:

1. List the names and venues of all events scheduled for December 2023.
2. Find the email addresses of all customers who have purchased a ticket for the Grand Music Festival. Each email should appear only once.
3. Calculate the total revenue generated from the Grand Music Festival.
4. Find the names of customers who bought tickets for the Grand Music Festival but NOT for the Winter Art Fair.
5. Find the name of the event that has sold the most tickets. If there is a tie, list all of them.

## Schema

Table `customer` (primary key `customer_id`): customer_id (Integer), name (Character), email (Character).

Table `event` (primary key `event_id`): event_id (Integer), name (Character), event_date (Date), venue (Character).

Table `ticket` (primary key `ticket_id`): ticket_id (Integer), event_id (Integer, foreign key), customer_id (Integer, foreign key), purchase_date (Date), price (Integer).

## Sample data

```
customer (customer_id, name, email):
1, Alice, alice@example.com
2, Ben, ben@example.com
3, Cathy, cathy@example.com

event (event_id, name, event_date, venue):
101, Grand Music Festival, 2023-11-25, City Arena
102, Winter Art Fair, 2023-12-10, Exhibition Hall
103, Tech Conference 2023, 2023-12-15, Convention Center

ticket (ticket_id, event_id, customer_id, purchase_date, price):
1001, 101, 1, 2023-10-01, 500
1002, 101, 2, 2023-10-02, 500
1003, 102, 2, 2023-10-03, 150
1004, 103, 3, 2023-10-04, 800
```

## Expected result (on the sample data)

Statement 1 (name, venue): Winter Art Fair / Exhibition Hall; Tech Conference 2023 / Convention Center.

Statement 2 (email): alice@example.com; ben@example.com.

Statement 3 (total_revenue): 1000.

Statement 4 (name): Alice.

Statement 5 (name): Grand Music Festival.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
