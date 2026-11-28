# Q313 — Self Join: Sports league

Source: https://judge.hkoi.org/task/Q313 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. List all teams in the "Premier League".
2. Find the average number of wins of all the teams.
3. For each team, find the names of all other teams in the same league that have achieved more wins. List the name of the team and the name of their more successful rival. Use the column aliases "team" and "rival" for the names of the two teams.
4. Find all pairs of teams in the same league that have the same number of wins. List the names of the two teams and their number of wins. Team that has smaller name alphabetically should appear in the first column. Use the column aliases "team", "rival" and "wins".

## Schema

Table `team` (primary key `team_id`): team_id (Integer), name (Character), league (Character), wins (Integer).

## Sample data

```
team (team_id, name, league, wins):
1, Manchester United, Premier League, 23
2, Arsenal, Premier League, 26
3, Liverpool, Premier League, 23
4, Manchester City, Premier League, 28
5, T1, LCK, 1
6, DN Freecs, LCK, 0
```

## Expected result (on the sample data)

Statement 1 (name): Manchester United; Arsenal; Liverpool; Manchester City.

Statement 2 (average_wins): 16.833333 (101 / 6).

Statement 3 (team, rival): Manchester United / Arsenal; Manchester United / Manchester City; Arsenal / Manchester City; Liverpool / Arsenal; Liverpool / Manchester City; DN Freecs / T1.

Statement 4 (team, rival, wins): Liverpool / Manchester United / 23.

## Notes

The judge rotates this task's dataset between page loads. An earlier variant seen on 28 Nov 2026 used a different schema and questions; the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
