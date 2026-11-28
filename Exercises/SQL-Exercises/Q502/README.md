# Q502 — Bus routes

Source: https://judge.hkoi.org/task/Q502 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 5 SQL statements:

1. Find out all the bus routes that originates from or terminates at 'Kowloon Tong Station'.
2. Find out the total bus fare charged using Octopus ID 29579664.
3. Find out all the bus routes that originates from and terminates at the same district.
4. Find out all the bus routes that serves the Sha Tin district, meaning that it originates from or terminates at Sha Tin district.
5. Find out all the bus routes that have been used once or no times in March 2023.

## Schema

Table `stop` (primary key `name`): name (Character), district (Character).

Table `route` (primary key `route_number`): route_number (Character), origin (Character, foreign key to stop), destination (Character, foreign key to stop), fare (Real).

Table `trip` (primary key `octopus_id` + `boarding_time`): octopus_id (Integer), boarding_time (Date and time), route_number (Character, foreign key).

## Sample data

```
stop (name, district):
Kowloon Tong Station, Sham Shui Po
Sun Tin Wai, Sha Tin
Sui Wo Court, Sha Tin
Mody Road, Yau Tsim Mong
Tai Hang Tung, Sham Shui Po

route (route_number, origin, destination, fare):
81K, Sui Wo Court, Sun Tin Wai, 5
80M, Kowloon Tong Station, Sui Wo Court, 6.2
281M, Sun Tin Wai, Kowloon Tong Station, 5.6
280X, Sui Wo Court, Mody Road, 9.8
203C, Tai Hang Tung, Mody Road, 5.4

trip (octopus_id, boarding_time, route_number):
40283460, 2023-03-14 07:56:15, 81K
40283460, 2023-03-15 18:23:50, 81K
29579664, 2023-02-24 07:12:32, 280X
29579664, 2023-03-05 18:35:25, 281M
29579664, 2023-03-08 16:15:40, 281M
68740634, 2023-03-08 21:44:20, 203C
68740634, 2023-04-08 11:50:11, 280X
```

## Expected result (on the sample data)

Statement 1 (route_number): 80M; 281M.

Statement 2 (SUM(fare)): 21 (9.8 + 5.6 + 5.6).

Statement 3 (route_number): 81K (Sha Tin → Sha Tin).

Statement 4 (route_number): 80M; 81K; 281M; 280X.

Statement 5 (route_number): 203C (used once in March 2023); 80M; 280X (not used in March 2023).

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
