# M17A8 Haskell's Challenge

Source: Internal Competitions / Brain Teasers — M17A8 Haskell's Challenge (2017 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem

No prose specification: the task is to reproduce what Alice's Haskell program does. Input: N (1 ≤ N ≤ 100), then an N × N matrix of 0s and 1s. Output: N lines of N integers. Alice's code (the specification, transcribed from the page):

```haskell
main = interact pure_main

pure_main :: String -> String
pure_main s = unlines.map (unwords.map show).f n $ x
    where n = read.head.lines $ s :: Int
          x = map (map read.words).tail.lines $ s
          f n x = foldl (g n) x [0..n-1]
          g n x i = fst.foldl (h n i) (x, 0) $ x
          h n i (x, j) y = (take j x ++ zipWith (+) y (map (y!!i *) (x!!i)) : drop (j + 1) x, j + 1)
```

## Answer

Unfolded, the semantics are: for each i = 0…n−1, fold over the rows of the matrix **as it stood at the start of that i-step**; row j is replaced by `orig_row_j + orig_row_j[i] × (the accumulator's current row i)` — where the accumulator's row i is its already-replaced version when j > i and the original when j ≤ i. The filed C++ reproduces this exactly and matches the printed 7 × 7 sample (which grows 2s in the top row: `0 1 1 1 1 2 2`). Values can grow quickly with N; 64-bit integers are used.

File: `solution.cpp` (C++17).
