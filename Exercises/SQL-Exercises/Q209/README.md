# Q209 — Aggregation: Sports Day (P.M.)

Source: https://judge.hkoi.org/task/Q209 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Get the name of the event and the number of teams in each of the relay event.
2. Get the name of the event and the number of disqualified teams in each of the relay event.
3. Get the name of the event, the fastest record, the slowest record and the average time in each of the relay event. Records which the team was disqualified should be excluded. For events that all teams were disqualified, the statistics should be null.
4. For relay events that has at least 3 teams that are not disqualified, get the name of the event and the sum of the finish time in each of those relay event.

## Schema

Table `relay_record` (primary key `class` + `event_name`):

| Column | Type | Meaning |
|---|---|---|
| class | Character | Class name |
| event_name | Character | Name of the relay event |
| finish_time | Real (nullable) | Finishing time in seconds; NULL if the team is disqualified |

## Sample data

```
class, event_name, finish_time
4A, 4x100, 53.25
4A, 4x200, 118.93
4B, 4x100, 54.15
5A, 4x400, 249.22
5B, 4x100, 53.57
5B, 4x400, 245.35
6A, 4x200, 120.78
6B, 4x200, NULL
```

## Expected result (on the sample data)

Statement 1 (event_name, count): 4x100 / 3; 4x200 / 3; 4x400 / 2.

Statement 2 (event_name, count): 4x100 / 0; 4x200 / 1; 4x400 / 0.

Statement 3 (event_name, fastest_time, slowest_time, average_time): 4x100 / 53.25 / 54.15 / 53.66; 4x200 / 118.93 / 120.78 / 119.86; 4x400 / 245.35 / 249.22 / 247.29.

Statement 4 (event_name, total_time): 4x100 / 160.97.

## Notes

This task was also solved directly on the judge on 27 Nov 2026 (SQL, no description added): Accepted, score 100, submission 1916038 — the archived queries are the ones submitted. Aggregates ignore NULL finish times automatically, so disqualified teams drop out of Statements 3 and 4, and an all-disqualified event would give NULL statistics as required.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
