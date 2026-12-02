# PC2214 Jordon and Locks

Source: CityU-HKSC group, PC2214. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2214 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Given a string $S$ ($|S| \le 10^5$, lowercase), count how many **different** strings of length 4 occur as a subsequence of $S$. (The statement does not define "different"; the sample settles it — `hksscc` has $\binom{6}{4} = 15$ positional subsequences but only 8 distinct strings.)

Sample: `hksscc` → 8.

## Answer

Per-length distinct-subsequence DP: $f[l]$ counts the distinct subsequences of length $l$ in the processed prefix. When character $c$ is processed, the new length-$l$ subsequences it creates equal $f[l-1]$ minus the value $f[l-1]$ had at the previous occurrence of $c$ (those were already created then); a per-(length, letter) snapshot stores that earlier value. Lengths update in descending order so $f[l-1]$ is still the pre-character value. The answer is at most $26^4 = 456976$.

Verification: the sample reproduces; 60 random short strings over a 3-letter alphabet match brute-force enumeration of index quadruples.
