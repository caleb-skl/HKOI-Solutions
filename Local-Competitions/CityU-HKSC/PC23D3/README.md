# PC23D3 Scoreboard

Source: CityU-HKSC group, PC23D3. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC23D3 — SQL task (column names must match; row order: total score descending, then participant ID ascending).

## Problem

From `Participants(participant_id, name)`, `Problems(problem_id, title)` and `Submissions(submission_id, participant_id, problem_id, score)`, display each participant's ID, name and total score, where the total is the sum over problems of the participant's highest score for that problem.

Sample: Alice 200, Bob 200, David 200, Carol 100, Eve 0.

## Answer

```sql
SELECT p.participant_id, p.name, COALESCE(SUM(b.best), 0) AS TotalScore
FROM Participants p
LEFT JOIN (
    SELECT participant_id, problem_id, MAX(score) AS best
    FROM Submissions
    GROUP BY participant_id, problem_id
) b ON b.participant_id = p.participant_id
GROUP BY p.participant_id, p.name
ORDER BY TotalScore DESC, p.participant_id ASC;
```

The sample does not show a participant with no submissions at all; the `LEFT JOIN` with `COALESCE(..., 0)` includes such a participant with total 0, matching "display … each participant".

Verification: run in SQLite against the sample data; returns the five expected rows in the expected order.
