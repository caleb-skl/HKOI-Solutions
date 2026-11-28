# Q311 — NATURAL JOIN: Film studio

Source: https://judge.hkoi.org/task/Q311 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 5 SQL statements:

1. Using the equi-join syntax (e.g., FROM table1, table2 WHERE table1.id = table2.id), find the titles of all movies directed by 'Christopher Nolan'.
2. Using NATURAL JOIN, list the titles of all movies along with the name of their director.
3. List the director's name and their total revenue (in millions).
4. List the names of all actors who appeared in the movie 'Inception'.
5. Find the name of each director and the total number of movies they have directed in this database. List only the directors who have directed more than one movie.

## Schema

Table `director` (primary key `director_id`): director_id (Integer), name (Character).

Table `movie` (primary key `movie_id`): movie_id (Integer), title (Character), release_year (Integer), director_id (Integer, foreign key), box_office_revenue (Integer, in millions).

Table `actor` (primary key `actor_id`): actor_id (Integer), name (Character).

Table `movie_actor` (primary key `movie_id` + `actor_id`): movie_id (Integer, foreign key), actor_id (Integer, foreign key).

## Sample data

```
director (director_id, name):
1, Christopher Nolan
2, James Cameron

movie (movie_id, title, release_year, director_id, box_office_revenue):
101, Inception, 2010, 1, 829
102, Titanic, 1997, 2, 2257
103, The Dark Knight Rises, 2012, 1, 1081

actor (actor_id, name):
1, Leonardo DiCaprio
2, Joseph Gordon-Levitt
3, Elliot Page
4, Kate Winslet

movie_actor (movie_id, actor_id):
101, 1
101, 2
101, 3
102, 1
102, 4
103, 2
```

## Expected result (on the sample data)

Statement 1 (title): Inception; The Dark Knight Rises.

Statement 2 (title, name): Inception / Christopher Nolan; The Dark Knight Rises / Christopher Nolan; Titanic / James Cameron.

Statement 3 (name, box_revenue): Christopher Nolan / 1910; James Cameron / 2257.

Statement 4 (name): Leonardo DiCaprio; Joseph Gordon-Levitt; Elliot Page.

Statement 5 (name, num_movies): Christopher Nolan / 2.

## Notes

The judge rotates this task's dataset between page loads. An earlier variant seen on 28 Nov 2026 used a different schema and questions; the version archived here is the one that repeated on consecutive loads. For Statement 2, `movie` and `director` share only the column name `director_id`, so the NATURAL JOIN equates exactly that column.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
