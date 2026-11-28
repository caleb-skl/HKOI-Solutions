-- 1
SELECT * FROM book WHERE isbn = '9781974715466';

-- 2
SELECT title FROM book WHERE genre = 'Technology';

-- 3
SELECT title, year FROM book WHERE author = 'Donald Knuth';

-- 4
SELECT DISTINCT author FROM book;
