# M1706 Anniversary Gifts

Source: [HKOI Online Judge — M1706](https://judge.hkoi.org/task/M1706) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Gifts are placed on a circle of N positions, each K steps clockwise from the previous, stopping before the first repeat; reading the gifts in position order gives an array A. Two players alternately swap an adjacent inversion of A; the player who cannot move WINS. Decide the winner for up to 10⁴ cases, N ≤ 10⁹.

Samples: (10,4), (5,1), (5,2), (5,3) → Yerin, Yuju, Yerin, Yerin.

## Answer

[solution.cpp](solution.cpp). Each swap removes exactly one inversion, so the winner is the parity of A's inversion count. With g = gcd(N, K), N′ = N/g, the array is a_j = (j·t) mod N′ where t = (K/g)⁻¹ mod N′ — the multiplication-by-t permutation of Z_{N′}. By Zolotarev's lemma and the CRT tensor rule its sign is: the Jacobi symbol (t | N′) for odd N′; always +1 for N′ = 2·odd; and (−1)^{(t−1)/2} when 4 | N′. Verified against direct simulation for every (N, K) with N ≤ 40.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
