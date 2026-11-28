-- 1
SELECT artist_name FROM performances WHERE festival_name = 'MusicFest' AND year = 2023;

-- 2
SELECT festival_name FROM performances WHERE year = 2024 GROUP BY festival_name HAVING COUNT(*) > 2;

-- 3
SELECT artist_name FROM performances WHERE festival_name = 'MusicFest' AND year = 2023 INTERSECT SELECT artist_name FROM performances WHERE festival_name = 'SoundWave' AND year = 2023;

-- 4
SELECT artist_name FROM performances WHERE festival_name = 'MusicFest' AND year = 2022 INTERSECT SELECT artist_name FROM performances WHERE festival_name = 'MusicFest' AND year = 2023 INTERSECT SELECT artist_name FROM performances WHERE festival_name = 'MusicFest' AND year = 2024;
