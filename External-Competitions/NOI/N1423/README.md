# N1423 - 購票 (Buying Tickets)

Source: HKOI Judge — NOI 2014 (External Competitions / NOI). Time limit 3.000 s; memory limit 512 MB.

## Problem

Cities 1…n form a tree rooted at city 1 (SZ): city v has parent f_v < v, road length s_v to its parent, a ticket price p_v per unit distance, a fixed fee q_v, and a maximum ride distance l_v for a ticket bought at v (s_v ≤ l_v). Travelling from v to the root, at any city u on the way you may buy a ticket there (cost p_u × distance + q_u) that carries you up to l_u towards the root, then buy again, and so on. For every city v = 2…n output the minimum total cost to reach city 1. n up to 2·10^5; distances up to 2·10^11.

## Sample

The 7-city sample gives `40`, `150`, `70`, `149`, `300`, `150`. (City 5's direct ride to the root would cost 145 but its length 11 exceeds l_5 = 10, so the optimum is 149 via city 2 — the page's explanation notes this.)

## Answer

See `solution.py`: with dist[v] the distance from the root and dp[1] = 0, dp[v] = q_v + p_v·dist[v] + min(dp[w] − p_v·dist[w]) over ancestors w with dist[w] ≥ dist[v] − l_v, evaluated by walking up the ancestor chain (parents precede children in the input). Verified on the sample and against an explicit ticket-graph Dijkstra brute force on random small trees. The ancestor walk is O(depth) per city — a correct reference implementation; the full constraints call for a Li Chao segment tree over the root path.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
