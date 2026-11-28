# 30508 — Word Morphing

Source: https://judge.hkoi.org/task/30508 · Time limit: 10.000 s · Memory limit: 256 MB

## Problem

Orlando changes words into "Orlando Soup", morphing one word into another under these rules: (1) in each step you can change just one letter of the previous word; (2) a letter can be changed just once; (3) all letters in the word must change. Given the original word, the morphed word and the intermediate words (unordered), find the morphing order from the original to the morphed word, and print all the words in that order, one per line.

## Input

The first line contains the number of words N (1 ≤ N ≤ 256) and then the number of letters in each word. The next line is the first (original) word, the third line is the morphed one; the rest are the intermediate words, unordered. All words in each set have the same size; all characters are letters (capital or not).

## Output

For each morphing, print all words from original to morphed, one word per line, in the morphing order.

## Samples

Sample 1 input:
```
6 5
remar
pitos
remas
remos
retos
ritos
```
Sample 1 output:
```
remar
remas
remos
retos
ritos
pitos
```

## Notes

Since each position changes exactly once and the final word is fixed, the letter at each position goes directly from the original letter to the morphed letter; a morphing is therefore exactly an ordering of the positions, where every prefix word (the original with the first k changed positions replaced by the morphed letters) must be one of the given words. The archived program searches those orderings depth-first. If some position has the same letter in the original and the morphed word, rule 3 cannot be satisfied and no morphing exists. The Input section also says the number of words is "unlimited", contradicting the N ≤ 256 bound, and does not state how several morphings would be separated in the input; the program reads sets of N words until the input ends.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
