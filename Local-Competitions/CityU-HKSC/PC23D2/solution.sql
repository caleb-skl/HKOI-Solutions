SELECT p.ProblemID,
       ROUND(SUM(CASE WHEN s.Status = 'Accepted' THEN 1 ELSE 0 END) * 1.0
             / NULLIF(COUNT(s.SubmissionID), 0), 2) AS AcceptanceRate
FROM Problem_Q2 p
LEFT JOIN Submission_Q2 s ON s.ProblemID = p.ProblemID
GROUP BY p.ProblemID
ORDER BY p.ProblemID ASC;
