# Q423 — INTERSECT: Festival analytics

Source: https://judge.hkoi.org/task/Q423 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. List the names of all artists who played at MusicFest in 2023.
2. Find the names of all festivals that had more than 2 artists performing in 2024.
3. Find the names of all artists who played at both MusicFest in 2023 AND SoundWave in 2023.
4. To find the most consistently booked artists, find the names of all artists who played at MusicFest in 2022, 2023, AND 2024.

## Schema

Table `performances` (primary key `performance_id`): performance_id (Integer), artist_name (Character), festival_name (Character), year (Integer).

## Sample data

```
performances (performance_id, artist_name, festival_name, year):
1, The Query Crew, MusicFest, 2022
2, The Query Crew, MusicFest, 2023
3, The Query Crew, MusicFest, 2024
4, Syntax Sirens, MusicFest, 2023
5, Syntax Sirens, SoundWave, 2023
6, Data Drivers, Codechella, 2024
7, Recursive Rhapsody, Codechella, 2024
8, Boolean Beats, Codechella, 2024
```

## Expected result (on the sample data)

Statement 1 (artist_name): The Query Crew; Syntax Sirens.

Statement 2 (festival_name): Codechella.

Statement 3 (artist_name): Syntax Sirens.

Statement 4 (artist_name): The Query Crew.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
