# N1513 - 壽司晚宴 (Sushi Dinner)

Source: HKOI Judge — NOI 2015 (External Competitions / NOI). Time limit 1.000 s; memory limit 512 MB.

## Problem

Sushi types have deliciousness values 2, 3, …, n (n ≤ 500). Two people, G and W, each choose any subset of the types (possibly empty). A plan is harmonious iff there is no value x chosen by G and value y chosen by W with gcd(x, y) > 1 (in particular nobody can both take the same type). Count the harmonious plans modulo p (p ≤ 10^10, not necessarily prime).

## Samples

`3 10000` → `9`; `4 10000` → `21`; `100 100000000` → `3107203`.

## Answer

See `solution.py`: every value ≤ 500 has at most one prime factor above 19, so factor out the eight small primes ≤ 19 into a bitmask and group values by their remaining large prime. Values sharing a large prime must go to the same person (or neither). A DP over disjoint mask pairs (primes used by G, primes used by W) processes one group at a time — skip it, give it to G, or give it to W; note only cross pairs are constrained, so adding a value to G only requires its mask to avoid W's mask, not G's. Verified on all samples and against brute force for n ≤ 11.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
