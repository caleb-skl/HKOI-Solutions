-- 1
SELECT word FROM dictionary WHERE LENGTH(word) = 3 AND word LIKE '%ar';

-- 2
SELECT word FROM dictionary WHERE word LIKE '%t_s%';

-- 3
SELECT word FROM dictionary WHERE LENGTH(word) - LENGTH(REPLACE(word, 'q', '')) = 1 AND LENGTH(word) - LENGTH(REPLACE(word, 'u', '')) = 1 AND LENGTH(word) > 2;

-- 4
SELECT word FROM dictionary WHERE LENGTH(word) >= 5 AND SUBSTR(word, 1, 5) LIKE '%z%';
