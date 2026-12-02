# PC2514 Candy Factory

Source: CityU-HKSC group, PC2514. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2514 — standard I/O. Limits: 1 s, 256 MB. (The page's constraint text misprints the $C$-index bounds with $N$ where $K$ is meant; $C$ has $K$ entries.)

## Problem

$N \le 10^5$ distinct candies are drafted in $N$ rounds: each round's winner takes their most-preferred candy still available, by fixed preference permutations $A$ (Alice) and $B$ (Bob). Bob's final set of candies is known to contain a given set $C$ of $K$ candies. Over all win sequences consistent with that, maximise the number of candies Alice took.

Samples: $A = 1\,3\,2$, $B = 3\,2\,1$ with $C = \{3\}$ gives 2; with $C = \{1\}$ gives 0 (Bob must take 3 and 2 first, and Alice can never be allowed a round, since her top candy is 1).

## Answer

The taken set is always an $A$-prefix union a $B$-prefix, so the position is two pointers. Greedy: Alice moves whenever her most-preferred remaining candy is not in $C$ — her takes only clear the way and can never force Bob into extra takes. When her best remaining candy is in $C$ she is blocked and Bob's move is forced: he takes his own best remaining candy (the $C$ candy if its blockers are gone, otherwise a blocker he must take himself). Simulating this with two monotone pointers is $O(N)$; Bob's move count is his minimum possible total, and the answer is $N$ minus it.

Verification: both samples reproduce; 50 random small instances match an exhaustive search over all win sequences.
