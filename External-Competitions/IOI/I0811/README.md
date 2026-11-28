# I0811 - Type Printer

Source: HKOI Judge — IOI 2008 "Type Printer" (External Competitions / IOI). Time limit 1.000 s; memory limit 64 MB.

## Problem

A printer holds a current word, initially empty. Operations: type a letter (appended to the current word), delete the last letter (only if any), or print the current word. Given N distinct lowercase words (length 1–20, N ≤ 25,000), print all of them in any order using as few operations as possible; letters may remain in the printer at the end. Output the minimum number of operations M, then M lines each holding one operation: the letter typed, `-` for a deletion, or `P` for a print.

## Sample

Input:

```
3
print
the
poem
```

Output: `20` followed by 20 operations (the page's sequence types "the", prints, deletes back, types "poem" reusing nothing, prints, deletes to "p", then types "rint" and prints "print").

## Answer

See `solution.py`: build the words' trie. Any printing order is a walk on the trie; every edge must be descended, and an edge needs a matching deletion unless it lies on the path to the word printed last. The minimum is therefore N + 2·(trie edges) − (deepest word's depth), achieved by a depth-first walk that explores the deepest word's branch last at every node. Verified on the sample (M = 20, sequence simulated) and against BFS brute force on small word sets.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2008 organizer. Task used under fair use as a license was not specified.
