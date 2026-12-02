# PC23D2 Online Judge System

Source: CityU-HKSC group, PC23D2. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC23D2 — SQL task (column order and row order must match).

## Problem

From `Problem_Q2(ProblemID, ProblemName, ProblemDescription)` and `Submission_Q2(SubmissionID, ParticipantID, ProblemID, SubmissionTime, Score, Status)`, compute each problem's acceptance rate — the share of its submissions whose `Status` is `Accepted` — rounded to two decimal places, `NULL` for a problem with no submissions, one row per problem ordered by `ProblemID` ascending. (In the sample data `Status = 'Accepted'` coincides with `Score = 100`; the statement's emphasis on the Status column is what the query follows.)

Sample: problem 1 has 4 Accepted of 6 submissions → 0.67; problem 2 has none → NULL.

## Answer

```sql
SELECT p.ProblemID,
       ROUND(SUM(CASE WHEN s.Status = 'Accepted' THEN 1 ELSE 0 END) * 1.0
             / NULLIF(COUNT(s.SubmissionID), 0), 2) AS AcceptanceRate
FROM Problem_Q2 p
LEFT JOIN Submission_Q2 s ON s.ProblemID = p.ProblemID
GROUP BY p.ProblemID
ORDER BY p.ProblemID ASC;
```

The `LEFT JOIN` keeps problems with no submissions; `COUNT(s.SubmissionID)` is 0 for them, and `NULLIF` turns the division into `NULL` rather than an error or a spurious 0.

Verification: run in SQLite against the sample data; returns `(1, 0.67)` and `(2, NULL)`.
