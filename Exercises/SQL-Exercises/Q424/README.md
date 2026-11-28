# Q424 — EXCEPT: Forum user activity

Source: https://judge.hkoi.org/task/Q424 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find the usernames of all users who have never created a thread.
2. To find users who start conversations but don't participate further, find the usernames of users who have created a thread but have never posted a reply.
3. To find users who only participate in existing conversations, find the usernames of users who have posted a reply but have never created their own thread.
4. Find the "pure commenters": users who have posted a reply, but have never created a thread AND have never liked a post.

## Schema

Table `actions` (primary key `action_id`): action_id (Integer), username (Character), action_type (Character — 'Create Thread', 'Post Reply' or 'Like Post').

## Sample data

```
actions (action_id, username, action_type):
1, Alice, Create Thread
2, Alice, Post Reply
3, Alice, Like Post
4, Bob, Create Thread
5, Charlie, Post Reply
6, David, Post Reply
7, David, Like Post
8, Eve, Like Post
```

## Expected result (on the sample data)

Statement 1 (username): Charlie; David; Eve.

Statement 2 (username): Bob.

Statement 3 (username): Charlie; David.

Statement 4 (username): Charlie.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
