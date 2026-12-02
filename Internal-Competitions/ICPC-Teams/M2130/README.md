# M2130 Attractive Chain

Source: [HKOI Online Judge — M2130](https://judge.hkoi.org/task/M2130) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). From 2021 Mini Competition III.

## Problem

Given N (1 ≤ N ≤ 10000), choose N distinct integers from 1 to 10000. A chain is a sequence (repetitions allowed) of these integers; it is attractive if the product of every contiguous subarray is not a perfect square. Output the maximum possible length L and a chain attaining it.

Sample: N = 2 → L = 3, chain 6 7 6.

## Answer

[solution.cpp](solution.cpp). A product is a perfect square iff the squarefree kernels of its factors XOR (as prime sets) to the empty set, so a chain is attractive iff all its prefix kernel-XORs are distinct. The prefixes lie in the span of the chosen kernels, of dimension d ≤ min(N, π(10000)) — the kernels of numbers up to 10000 are spanned by the primes up to 10000 — hence L ≤ 2^d − 1. Choosing the first N primes as the integers and stepping by the ruler-function sequence (step t uses the (ctz(t) + 1)-th prime, the binary reflected Gray code) makes the prefix XORs run through all 2^N values exactly once, attaining L = 2^N − 1 with each of the N integers used. The output is inherently exponential in N, so the chain is streamed; the statement does not say whether every chosen integer must appear in the chain, and this construction satisfies the stricter reading anyway. Verified for N = 1..10 (length, distinctness, attractiveness checked by kernel factorisation).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
