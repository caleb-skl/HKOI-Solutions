# M1763 Command Centres

Source: [HKOI Online Judge — M1763](https://judge.hkoi.org/task/M1763) · File I/O (`command.in` / `command.out`), 1.0 s, 256 MB.

## Problem

There are N outposts (attacking one costs c_i) and M command centres (attacking one rewards r_i); values ≤ 10^6, N, M ≤ 50. A matrix a_{i,j} says whether facility i protects facility j. Facilities are attacked one at a time, and a facility can only be attacked when every facility protecting it is already down; a protector that is never attacked blocks its protectees forever. Maximise the net energy gain.

## Samples

```
4 4, weights 7 2 3 6 | 10 10 3 5, protection as on the page -> 11   (attack outposts 1, 2 and centres 5, 6)
2 1, weights 1 1 | 100, facilities 1 and 2 protect each other and 1 protects 3 -> 0
```

## Answer

[solution.cpp](solution.cpp) — The attacked set must be closed under protectors (an unattacked protector blocks forever) *and* induce an acyclic protection graph (an attack order must exist) — sample 2 turns on this: pure maximum closure would take all three facilities for 98, but 1 and 2 protect each other so neither can fall first. A closed set contains all or none of each strongly connected component, and a component with a directed cycle (size > 1; there are no self-loops) can never be attacked; everything it protects, transitively, is excluded too. What remains is a maximum weight closure of a DAG, solved by one min cut (source → positive weights, negative weights → sink, infinite-capacity arcs j → i for "i protects j") with Dinic's algorithm. Verified against both samples and 200 random cases against subset enumeration with the closed-and-acyclic feasibility rule.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
