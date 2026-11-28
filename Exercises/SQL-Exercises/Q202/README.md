# Q202 — SELECT: Finding specific books

Source: https://judge.hkoi.org/task/Q202 · Checker: Column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Get all information about the book with ISBN 9781974715466.
2. Get the title of all Technology books.
3. Get the title and year of all books written by Donald Knuth.
4. Get the distinct authors of all books.

## Schema

Table `book` (primary key `isbn`):

| Column | Type | Meaning |
|---|---|---|
| isbn | Character | ISBN of the book |
| title | Character | Title of the book |
| author | Character | Author of the book |
| year | Integer | Year of publication |
| genre | Character | Genre of the book |

## Sample data

```
isbn, title, author, year, genre
9781119601556, C++ For Dummies, Dan Gookin, 1988, Technology
9781974715466, SPY x FAMILY, Tatsuya Endo, 2019, Fiction
9780553103540, A Game of Thrones, George R. R. Martin, 1996, Fantasy
9780201896831, The Art of Computer Programming Vol. 1, Donald Knuth, 1968, Programming
9780201896848, The Art of Computer Programming Vol. 2, Donald Knuth, 1969, Programming
9781974710522, Demon Slayer, Koyoharu Gotouge, 2016, Fiction
9781591169208, Fullmetal Alchemist, Hiromu Arakawa, 2001, Fantasy
```

## Expected result (on the sample data)

Statement 1: the single row 9781974715466, SPY x FAMILY, Tatsuya Endo, 2019, Fiction.

Statement 2 (title): C++ For Dummies.

Statement 3 (title, year): The Art of Computer Programming Vol. 1 / 1968; The Art of Computer Programming Vol. 2 / 1969.

Statement 4 (author, distinct): Dan Gookin; Tatsuya Endo; George R. R. Martin; Donald Knuth; Koyoharu Gotouge; Hiromu Arakawa.

## Notes

An earlier load of this page (28 Nov 2026) showed a different 12-book dataset of classics and different questions (Fantasy titles, Technology titles, books by George Orwell, distinct genres); the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
