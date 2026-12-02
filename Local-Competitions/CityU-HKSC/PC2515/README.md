# PC2515 Exclusive Paths

Source: CityU-HKSC group, PC2515. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2515 — standard I/O. Limits: 2 s, 256 MB.

## Problem

On an $N \times M$ binary grid ($N, M \le 1500$), Alice and Bob each walk from $(1,1)$ to $(N,M)$ moving only right or down; a path's value is the binary number formed by the cells it visits (first cell most significant, length $N+M-1$). Choose the two paths to maximise the bitwise XOR of their values, and output that XOR as a binary string of length exactly $N+M-1$. (Despite the title, the statement imposes no disjointness on the two paths.)

Sample: the $3 \times 3$ grid $0\,1\,1 / 0\,0\,0 / 1\,1\,0$ gives `01110` (paths $01000_2 = 8$ and $00110_2 = 6$).

## Answer

Maximise the XOR greedily from the most significant bit. Both paths advance along anti-diagonals $i + j = k$; the state is the set of reachable pairs (Alice's cell, Bob's cell) on the current diagonal consistent with the XOR prefix fixed so far. Each step expands every pair by one move of each path, then keeps only pairs whose next XOR bit is 1 if any exist, else those with 0. The frontier is stored as one bitset per Alice row over Bob's rows, so an expansion is a handful of word operations per row ($X \mathbin{|} (X \ll 1)$ accounts for Bob moving right or down), easily fast enough for $1500 \times 1500$.

Verification: the sample reproduces; 40 random small grids match enumeration of all path pairs.
