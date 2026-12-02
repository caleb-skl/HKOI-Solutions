# M16A5 MIPS S163 Checker

Source: Internal Competitions / Special Topics — M16A5 MIPS S163 Checker (2016 Misc CS Topics). MIPS assembly only, 1.000 s / 256 MB.

## Problem

A sequence of positive integers is an *S163 sequence* if it contains no subsequence of length 3 that forms an arithmetic sequence. Given N (1 ≤ N ≤ 100) and N values a_i (1 ≤ a_i ≤ 100, one per line; the page's wording "the next N lines contains the output sequence" is a slip for *input* sequence), print exactly `Accepted` if the sequence is S163, otherwise `Wrong Answer`. Samples: 3, 4, 1, 2 → Accepted; 2, 4, 1, 3, 5 → Wrong Answer, with the page noting "(1,3,5) forms an arithmetic sequence". The page never says whether "subsequence" must be consecutive; the standard meaning — indices i < j < k, not necessarily adjacent — is used here (the samples do not distinguish the two readings: the (1,3,5) in sample 2 happens to be adjacent as well).

## Answer

Store the values in a 400-byte array, then test every triple i < j < k for a_i + a_k = 2·a_j (at most C(100,3) = 161,700 triples). Print the verdict string with no trailing newline. Validated on the real SPIM emulator: both samples plus 40 random sequences against a Python reference — all correct.

File: `solution.asm` (MIPS assembly, SPIM syscalls).
