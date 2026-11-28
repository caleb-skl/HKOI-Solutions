-- 1
SELECT DISTINCT author FROM posts WHERE likes > 10;

-- 2
SELECT title FROM posts WHERE likes >= 10 OR post_id NOT IN (SELECT post_id FROM comments);

-- 3
SELECT posts.author, COUNT(comments.comment_id) * 1.0 / COUNT(DISTINCT posts.post_id) AS avg_comments FROM posts LEFT JOIN comments ON comments.post_id = posts.post_id GROUP BY posts.author;

-- 4
SELECT DISTINCT p.author FROM posts p LEFT JOIN comments c ON c.post_id = p.post_id GROUP BY p.post_id, p.author HAVING COUNT(c.comment_id) > ANY (SELECT COUNT(c2.comment_id) FROM posts p2 LEFT JOIN comments c2 ON c2.post_id = p2.post_id WHERE p2.author = 'Eve Wilson' GROUP BY p2.post_id);
