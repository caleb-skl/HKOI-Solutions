# Q201 — SELECT: Library collection

Source: https://judge.hkoi.org/task/Q201 · Checker: Column names: any; column order: must match; row order: must match

## Problem

Write 4 SQL statements:

1. Get all information about all books.
2. Get the title and author of all books.
3. Get the title, author and genre of all books published before 1985.
4. Get all information about the books published after 2000.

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

Statement 1 (isbn, title, author, year, genre): all 7 rows of the sample data, in the order shown.

Statement 2 (title, author): C++ For Dummies / Dan Gookin; SPY x FAMILY / Tatsuya Endo; A Game of Thrones / George R. R. Martin; The Art of Computer Programming Vol. 1 / Donald Knuth; The Art of Computer Programming Vol. 2 / Donald Knuth; Demon Slayer / Koyoharu Gotouge; Fullmetal Alchemist / Hiromu Arakawa.

Statement 3 (title, author, genre): The Art of Computer Programming Vol. 1 / Donald Knuth / Programming; The Art of Computer Programming Vol. 2 / Donald Knuth / Programming.

Statement 4 (isbn, title, author, year, genre): the SPY x FAMILY (2019), Demon Slayer (2016) and Fullmetal Alchemist (2001) rows.

## Notes

An earlier load of this page (28 Nov 2026) showed a different 12-book dataset of classics and different questions (books before/after 1900); the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
