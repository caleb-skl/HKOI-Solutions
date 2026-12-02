# NP1703 棋盤 (Chessboard)

Source: CSP-JS-and-NOIP group, NP1703. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1703 — file I/O: `chess.in` / `chess.out`. Limits: 1 s, 256 MB.

## Problem

An $m \times m$ board ($m \le 100$) has $n \le 1000$ coloured cells (0 = red, 1 = yellow); the rest are uncoloured. Walk from $(1,1)$ to $(m,m)$ moving 4-directionally, always standing on a coloured cell. Stepping onto a cell of the same colour costs 0, of the other colour costs 1. Magic: pay 2 coins to make the next uncoloured cell you step onto temporarily a colour of your choice; magic cannot be used twice in a row — after a magic step you must step onto an originally coloured cell before using it again, and the temporary cell reverts when you leave it. Output the minimum cost, or $-1$ if unreachable. (This is NOIP 2017 "chessboard".)

Samples: 8 and −1.

## Answer

Dijkstra over states (cell, current colour). Originally coloured cells have a fixed colour; an uncoloured cell can be stood on only as a temporary cell. Two observations keep the state space at $2m^2$: from a temporary cell, magic is unavailable, so only originally coloured neighbours can be entered; and the temporary colour should always be chosen equal to the colour of the cell you came from — any other choice costs at least as much on entry (2 + colour-difference instead of 2) and at least as much on exit, so it is dominated. From an originally coloured cell, coloured neighbours cost 0/1 by colour match and uncoloured neighbours cost 2 via magic. If $(1,1)$ is uncoloured the answer is $-1$; the target may be reached either as an originally coloured cell or as a temporary cell.

Verification: both samples reproduce; 300 random boards ($m \le 6$) matched a literal game-state Dijkstra that models magic explicitly with both temporary-colour choices and the entry colour-difference cost.
