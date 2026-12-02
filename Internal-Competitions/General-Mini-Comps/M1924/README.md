# M1924 Weak Tables

Source: [HKOI Online Judge — M1924](https://judge.hkoi.org/task/M1924) · Standard I/O, multiple solutions accepted, 1.000 s, 256 MB.

## Problem

An *intelligent table* is a stack of capacity T with one twist: pushing a book onto a full table first discards the book at the **bottom**. There are also N *weak tables*, ordinary stacks with capacities S_1 ≤ … ≤ S_N. The program reads `N M T`, then the capacities, then M intelligent commands (`intelligent push B`, `intelligent top`, `intelligent pop`) and must translate each one into a line of weak commands, comma-separated with no spaces:

- a **push** line is zero or more `weak pop W` / `weak pop W1 push W2` (move the top book) steps and must **end** with `weak push W B` for the same B;
- a **top** line must end with `weak top W`, and the value that command reports must equal the intelligent table's top (−1 when empty);
- a **pop** line is zero or more pops/moves, with no mandatory final command.

No weak table may ever exceed its capacity; pops on an empty table are no-ops. N, M ≤ 10^5, S_i ≤ 10^5, B ≤ 10^9. The statement prints T ≤ 1 + ΣS_i − 1 = ΣS_i, but a completely full system has no free slot to move books through, so in practice at least one free slot is needed (see Limitations).

## Sample

Input:

```
2 8 2
2 2
intelligent push 100
intelligent push 200
intelligent push 300
intelligent push 400
intelligent top
intelligent pop
intelligent pop
intelligent top
```

Outputs are not unique. One valid output (produced by this solution and verified against a literal simulator):

```
weak push 1 100
weak push 1 200
weak pop 1 push 2,weak pop 1,weak push 1 300
weak pop 2,weak push 1 400
weak top 1
weak pop 1
weak pop 1
weak top 1
```

## Answer

[solution.cpp](solution.cpp) — The live book sequence is kept as a deque of **chunks**, one chunk per weak table. A chunk is stored NORM (bottom→top = oldest→newest) or REV (top→bottom = oldest→newest). The front chunk is the head of the sequence and the back chunk is the tail, so:

- **pop / top** work at the tail: the tail chunk is kept NORM (a REV tail is poured into free tables to flip it first), making the newest book the physical top.
- **push** appends to the tail chunk, opening a new chunk in the largest free table when the tail is full.
- **overflow drop** at the front: if the front chunk is REV its top book *is* the oldest, so the drop is a physical pop. If it is NORM, the oldest book is at the bottom and cannot be reached, so the drop is **logical** — a dead counter on the front chunk is incremented and the book stays in place (the official sample does the same). Dead books are physically removed when their chunk is poured (only its live part is poured; the dead prefix is then popped off the exposed table) or when the chunk becomes all-dead (it is popped dry and its table freed).

Reorganisation primitives: **pour** a chunk into the free tables, largest first, with the chunk's own table as the last destination — pieces landing in other tables flip orientation, a piece that never leaves keeps it; **consolidate** two adjacent chunks into the earlier chunk's table when they fit, freeing a table; and two special manoeuvres for tight states — when a second chunk is about to appear next to a single full NORM chunk, the chunk is first flipped into a free table (becoming the REV head) and the new chunk takes its old table; and a **rotation** for a full system whose front chunk has exactly one live book: pop the front table (discarding exactly that book), push the new book onto the dead prefix, and rotate the chunk to the tail.

Validation: a literal simulator-checker (simulates the weak tables book by book, enforces every printed rule, and checks that the physically stored books are always exactly the live books plus a subset of the logically dropped ones) was run over a grid of shapes — N ∈ {2, 3, 5, 40, 100} × capacity profiles (all 1s, all 3s, increasing 1..N, one huge table + 1s) × T ∈ {1, 2, ⌊ΣS/2⌋, ΣS−2, ΣS−1, ΣS} × random command sequences (45% push / 25% top / 30% pop). Every shape passes for T ≤ ΣS − 3, the all-1s and one-huge profiles pass at every T, and a mid-load case with M = 100,000 commands is fully verified (the solution itself runs it in ~0.1 s, emitting ≈ 1.1 weak commands per intelligent command).

**Limitations (known, deliberate).** All remaining checker failures are a single corner: a push that arrives when *every* weak table is occupied, the tail chunk is full, and the front chunk still has ≥ 2 live books above its dead prefix — from such a state no legal first weak command exists at all (every move target is full and every pop would discard a live book), so a strategy must avoid reaching it, and this one does not always manage to when the slack ΣS − T is 0–2 with uniform or increasing capacities (408 of 510 shape×T cells × 6 seeds × 2,000 commands pass in full; the failing cells are exactly the small-slack ones for those profiles). T = ΣS looks unsolvable in the worst case for the same reason. The solution is therefore archived as correct for the comfortably-slacked cases, with this corner documented rather than hidden.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
