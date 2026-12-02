# PL25D Diving Groupmates

Source: La-Salle-Pui-Ching-PC group, PL25D. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25D — standard I/O. Limits: 1 s, 256 MB.

## Problem

$N$ groupmates and $M$ tasks ($N, M \le 10^5$); task $i$ has a Person-in-Charge $\mathrm{PIC}_i$ and a set of peanuters ($\sum_i P_i \le 10^5$; the PIC is never a peanuter of the same task). Ben sends the $M$ reminders in an order of his choosing. When task $i$'s reminder is sent, $\mathrm{PIC}_i$ ignores it, while every peanuter of $i$ comes online and reads all reminders sent so far — handling each read task they are in charge of. Output an order maximising the number of handled tasks.

Samples: optima 2 of 3 and 2 of 5.

## Answer

Task $j$ is handled iff some task sent **after** $j$ has $\mathrm{PIC}_j$ among its peanuters (at $j$'s own sending, the readers are $j$'s peanuters, who never include $\mathrm{PIC}_j$). Build the task graph $j \to i$ iff $\mathrm{PIC}_j$ is a peanuter of $i$. A task fails iff all its out-neighbours precede it, so the last-sent task of every sink SCC of this graph fails, giving at least one failure per sink SCC; and one per sink SCC is achievable, hence $\text{max handled} = M - \#\{\text{sink SCCs}\}$.

The order is constructed without materialising the task graph (a person who is PIC of many tasks and peanuter of many more would blow it up quadratically): work on the bipartite task/person graph ($j \to \mathrm{PIC}_j$; $u \to i$ for $i$ peanutered by $u$), which has the same SCC structure on tasks and only $M + \sum P_i$ edges. Take SCCs and a topological order of the condensation; inside each component, root at a task with an edge to a later component (any task for a sink component — it becomes the component's one failure) and order tasks by decreasing BFS distance to the root in the reversed bipartite graph: for a non-root task $j$, the node after $\mathrm{PIC}_j$ on a shortest path to the root is a task in $A_{\mathrm{PIC}_j}$ at distance $\mathrm{dist}(j) - 2$, hence sent later, and it witnesses $j$ being handled.

Verification: both samples attain the optimum; 200 random small instances ($M \le 8$) matched brute force over all permutations, both in the handled count and in the formula $M - \#\{\text{sink SCCs}\}$.
