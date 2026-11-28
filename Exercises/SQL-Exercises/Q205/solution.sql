-- 1
SELECT name, test1 * 0.2 + test2 * 0.2 + final * 0.6 AS weighted_mark FROM result;

-- 2
SELECT name FROM result WHERE test1 * 0.2 + test2 * 0.2 + final * 0.6 >= 90;

-- 3
SELECT name FROM result WHERE final > test1 AND final > test2;

-- 4
SELECT name FROM result WHERE ABS(test1 - test2) > 10;
