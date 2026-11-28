-- 1
SELECT name FROM team WHERE league = 'Premier League';

-- 2
SELECT AVG(wins) AS average_wins FROM team;

-- 3
SELECT a.name AS team, b.name AS rival FROM team a JOIN team b ON a.league = b.league AND b.wins > a.wins;

-- 4
SELECT a.name AS team, b.name AS rival, a.wins AS wins FROM team a JOIN team b ON a.league = b.league AND a.wins = b.wins AND a.name < b.name;
