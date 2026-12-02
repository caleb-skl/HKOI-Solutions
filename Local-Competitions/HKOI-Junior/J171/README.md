# J171 Acronym

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J171). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given an acronym A, several guesses, and a word sequence S (the last input line), a guess is reasonable iff A can be formed from the first letters of its words in order and the chosen words appear in S in the same order. For each reasonable guess, output the standard form (first letter capitalised, the rest lowercased) of the lexicographically smallest subsequence of the guess which forms A; otherwise output "No :(". Words are compared character by character by ASCII code, and sequences word by word. Total input is at most 10⁶ characters.

Two sample-driven readings matter. First, the S-side condition involves only the words' initials: in the sample, the guess's chosen word "olimpiada" does not occur in S (whose corresponding word is "olymPica"), yet the guess is reasonable — so reasonableness reduces to A being a subsequence of the guess's initials and of S's initials. Second, a subsequence "forms A" when A is a subsequence of its initials, not necessarily equal: the sample answer keeps the extra word "En", because at the first differing position the raw word "en" is smaller than "informatica" in ASCII. Comparison is therefore on the original words, with standard form applied only for output.

## Answer

Feasibility of completing a partial pick is precomputed with f[i], the longest suffix of A matchable as a subsequence of the initials from word i onward. The smallest subsequence is built greedily: with k letters of A covered, the next word is the smallest word (earliest occurrence on ties) that still allows completion — a word whose initial is A[k] advances the cover and needs f ≥ M − k − 1 after it, any other word needs f ≥ M − k. Range-minimum segment trees (one over all words, one per initial letter) make each pick O(log n). The process stops as soon as all M letters are covered.

Validation: the sample reproduces exactly (including the kept "En"), and 200 random small cases agree with brute-force enumeration of all subsequences. Nothing was submitted to the judge; solutions are written and tested locally only.
