# NP1903 — 紀念品 (Souvenir)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1903). Time limit 1.000 s, memory limit 256 MB. (The problem statement is © China Computer Federation.)

## Problem

Xiao Wei knows the price of each of `N` souvenir types on each of the next `T` days. Every day he may buy and sell any number of souvenirs any number of times at that day's prices; money from a sale can be reused the same day, and souvenirs bought that day can be resold that day. After day `T` his foresight ends, so he must sell everything on day `T`. Starting with `M` coins, maximise the coins he ends with.

Constraints: `T ≤ 100`, `N ≤ 100`, `M ≤ 1,000`, prices between 1 and 10,000, and it is guaranteed that the coins in hand can never exceed 10,000. (The page's guarantee line names 小明 instead of 小偉 — a wording slip in the statement; the bound is the same.)

Input is read from `souvenir.in`: the first line gives `T N M`; then `T` lines each give `N` prices. Output goes to `souvenir.out`.

### Samples

Input:

```
6 1 100
50
20
25
20
25
50
```

Output: `305`. (Buy 5 on day 2 at 20, sell on day 3 at 25 for 125; buy 6 on day 4 at 20, leaving 5; sell on day 6 at 50 for 300; total 305.)

Input:

```
3 3 100
10 15 20
15 17 13
15 25 16
```

Output: `217`. (Buy 10 of item 1 on day 1; sell for 150 on day 2 and buy 8 of item 2 and 1 of item 3 for 149, leaving 1; sell everything on day 3 for 216; total 217.)

## Answer

`solution.cpp` (C++17, file I/O via `freopen` on `souvenir.in` / `souvenir.out`). Since buy and sell prices are equal within a day and same-day resale is allowed, wealth is fully liquid at each day's prices — only the portfolio held overnight matters. With `c` coins at the end of day `i`, the best cash at the end of day `i+1` is `c + max_{x ≤ c} (g[x] − x)`, where `g[x]` is the maximum day-(`i+1`) value of items bought on day `i` with total cost at most `x` — an unbounded knapsack (cost = day-`i` price, value = day-(`i+1`) price) with capacity 10,000, the guaranteed coin bound. The final transition already sells everything, as required on day `T`.

## Verification

Both samples reproduce (305; 217). Checked against an exhaustive portfolio-enumeration search on 200 random tiny instances — 0 mismatches.
