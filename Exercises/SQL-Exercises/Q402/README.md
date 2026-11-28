# Q402 — Subqueries: Blog post & comment analysis

Source: https://judge.hkoi.org/task/Q402 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find authors who have at least one post with more than 10 likes. The result should include the author name.
2. Find posts that have no comments OR at least 10 likes. The result should include the post title.
3. Find the average number of comments per post for each author. The result should include the author name and the average number of comments.
4. Find authors whose posts have more comments than any post by Eve Wilson. The result should include the author name.

## Schema

Table `posts` (primary key `post_id`): post_id (Integer), title (Character), author (Character), likes (Integer).

Table `comments` (primary key `comment_id`): comment_id (Integer), post_id (Integer), commenter (Character), content (Character).

## Sample data

```
posts (post_id, title, author, likes):
1, Introduction to SQL, Alice Chen, 15
2, SQL Basics, Bob Lee, 15
3, Advanced SQL, Alice Chen, 8
4, Data Science, Bob Lee, 5

comments (comment_id, post_id, commenter, content):
1, 1, David Wong, Great post!
2, 1, Emma Lee, Very helpful
3, 3, Frank Chan, Interesting
4, 3, Grace Ho, Thanks for sharing
```

## Expected result (on the sample data)

Statement 1 (author): Alice Chen; Bob Lee — matches the rule.

Statement 2 (title): the page shows only SQL Basics and Data Science (the two posts with no comments), but Introduction to SQL (15 likes) also satisfies "at least 10 likes"; the archived query returns all three titles on this data.

Statement 3 (author, avg_comments): Alice Chen / 2 matches; the page shows Bob Lee / 1, but his two posts have 0 comments each, so the rule gives Bob Lee / 0.

Statement 4 (author): Eve Wilson has no posts in the printed data, so an ANY comparison against her posts' comment counts is empty and the archived query returns no authors on this data; the page nevertheless lists Alice Chen and Bob Lee.

## Notes

The judge rotates these datasets between loads, and on this page the printed expected results do not all follow from the printed sample data (they appear to have been generated from a different rotation). The archived queries implement the statements exactly as written; each mismatch is flagged in the expected-result section.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
