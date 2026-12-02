SELECT p.participant_id, p.name, COALESCE(SUM(b.best), 0) AS TotalScore
FROM Participants p
LEFT JOIN (
    SELECT participant_id, problem_id, MAX(score) AS best
    FROM Submissions
    GROUP BY participant_id, problem_id
) b ON b.participant_id = p.participant_id
GROUP BY p.participant_id, p.name
ORDER BY TotalScore DESC, p.participant_id ASC;
