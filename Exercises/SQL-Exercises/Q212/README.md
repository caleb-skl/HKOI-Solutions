# Q212 — String: Scrabble

Source: https://judge.hkoi.org/task/Q212 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. There is a double-letter square, with letters AR next to it. You want to place just one tile on the square. Find the 3-letter word(s) that ends with AR.
2. There is a triple-word square. To the left of it is a letter T and to the right of it is a letter S. Find the word(s) that has a T, an S and exactly one letter between them.
3. The letter Q is worth 10 points. You have one Q and one U. Find the word(s) that has exactly one Q, exactly one U and some other letters in it. (The page's wording contains a duplicated "that you that"; the meaning is as paraphrased here.)
4. The letter Z is also worth 10 points. Find the word(s) whose length is at least 5 and that has at least one Z in the first 5 letters. (Same duplicated wording on the page.)

## Schema

Table `dictionary` (no primary key shown):

| Column | Type | Meaning |
|---|---|---|
| word | Character | Allowed word in the Scrabble dictionary (lowercase) |

## Sample data

```
word
bar
car
test
toast
quark
queue
amazing
aqua
quiz
synthesize
zeal
```

## Expected result (on the sample data)

Statement 1 (word): bar, car.

Statement 2 (word): test.

Statement 3 (word): quark, aqua, quiz.

Statement 4 (word): amazing.

## Notes

In Statement 2 the LIKE pattern '%t_s%' uses '_' for exactly one arbitrary letter between T and S. In Statement 3 the letter counts are computed by removing the letter with REPLACE and comparing lengths.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
