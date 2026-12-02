# NP2321 — 詞典 (dict)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2321). Time limit 1.000 s, memory 512 MB. File I/O: read from dict.in, write to dict.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

There are n ≤ 3000 distinct words, all of length m ≤ 3000, over lowercase letters. Any word may be replaced by any anagram of itself (swap any two characters, any number of times), independently of the others. For each i, decide whether the words can be permuted so that w_i′ is lexicographically strictly smaller than every other w_j′ (j ≠ i). For n = 1 the property holds by convention. Output the 0/1 string of answers.

Sample: abandon, bananaa, baannaa, notnotn → 1110.

## Answer

`solution.cpp` (C++17). Fix word i and a candidate permutation s of it. Every other word j can simultaneously be made larger than s iff maxPerm(w_j) > s (choose its largest anagram), so with M_i = min over j ≠ i of maxPerm(w_j), feasibility is monotone in s and the best choice is s = minPerm(w_i). Hence a_i = 1 iff minPerm(w_i) < M_i. The min/max anagrams are the letters sorted ascending/descending (counting sort, O(n·m) total), and M_i for all i comes from the smallest and second-smallest maxPerm values.

## Verification

Sample reproduces. 150 random small word sets against brute force over all distinct permutations of every word: 0 mismatches.
