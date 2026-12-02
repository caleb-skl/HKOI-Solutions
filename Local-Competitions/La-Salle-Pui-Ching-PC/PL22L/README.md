# PL22L — Linear Game

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22L). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Team A has `N` players on the left and team B has `M` players on the right (`1 ≤ N, M ≤ 2×10⁵`), each with a fixed Rock/Paper/Scissors move; the second input line is the string of all `N + M` moves from left to right. Everyone walks towards the other team at the same speed. When two opposing players meet head-to-head they play one round: the loser is eliminated, and on a draw the winner is decided randomly (either player may win). Once one team is wiped out, its opponents survive forever. Count how many distinct players could possibly be among the final survivors, over all possible draw outcomes.

### Samples

Input:

```
2 3
SSPRP
```

Output: `2`. (Player 2 (S) eliminates player 3 (P), then player 4 (R) eliminates players 2 and 1; players 4 and 5 survive.)

Input:

```
3 3
PRPSPR
```

Output: `3`. (The fight can reduce to player 1 (P, team A) facing players 5 (P) and 6 (R) of team B: if player 1 wins the draw against player 5 it goes on to beat player 6 and survives alone; if player 5 wins, players 5 and 6 both survive. Possible survivors: {1, 5, 6}.)

## Answer

`solution.cpp` (C++17). The battle is a queue fight: A's front (its rightmost surviving player) meets B's front (its leftmost), the loser is eliminated, and the winner meets the next opponent. The only freedom is at draws. At a draw, letting your own team win is weakly dominant for wiping out the opposing team — the winning side loses nobody and the loser's team loses its front, and having an extra front player can never hurt (it acts as a shield that may also score kills). Hence:

- A wipes out B under *some* draw outcomes iff it does so in the simulation where A wins every draw, and that simulation also maximises A's surviving front `i*` — A's possible survivors are exactly players `1..i*` (or none).
- Symmetrically, B's possible survivors are exactly players `j*..N+M` from the simulation where B wins every draw (or none).

Two two-pointer simulations, each eliminating one player per battle, give an `O(N + M)` algorithm.

## Verification

Both samples reproduce (2; 3). The two-simulation characterisation was checked against an exhaustive BFS over all draw outcomes on 3,000 random small line-ups, and the compiled C++ against the same BFS on 300 further random line-ups — 0 mismatches. A maximum-size line-up (`N = M = 2×10⁵`) runs in about 0.01 s on the archive machine.
