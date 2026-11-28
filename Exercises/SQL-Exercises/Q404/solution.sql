-- 1
SELECT DISTINCT song_title FROM playlist_songs WHERE playlist_id IN (SELECT playlist_id FROM playlist_songs GROUP BY playlist_id HAVING COUNT(*) > 5);

-- 2
SELECT song_title FROM playlist_songs WHERE playlist_id IN (SELECT playlist_id FROM playlist_songs GROUP BY playlist_id HAVING COUNT(*) <= 5) GROUP BY song_title HAVING COUNT(DISTINCT playlist_id) = (SELECT COUNT(*) FROM (SELECT playlist_id FROM playlist_songs GROUP BY playlist_id HAVING COUNT(*) <= 5));

-- 3
SELECT AVG(cnt) AS avg_songs FROM (SELECT COUNT(*) AS cnt FROM playlist_songs GROUP BY playlist_id);

-- 4
SELECT SUM(cnt) AS num_songs FROM (SELECT COUNT(*) AS cnt FROM playlist_songs GROUP BY playlist_id HAVING COUNT(*) <= 5);
