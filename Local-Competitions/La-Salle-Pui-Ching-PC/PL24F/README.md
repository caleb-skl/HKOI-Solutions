# PL24F Fans Only

Source: La-Salle-Pui-Ching-PC group, PL24F. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24F — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

$N$ fans and $M$ extension sockets (strips), plus one master socket with a single slot that accepts any plug. Strip $i$ has $K_i \ge 2$ slots: one leftmost (accepts L and A plugs), one rightmost (accepts R and A plugs), and $K_i - 2$ middle slots (A plugs only). Every fan and every strip has a plug of type L, R or A; a strip's slots supply power only if the strip is itself plugged, directly or indirectly, into the master. Unused strips need not be plugged in. Decide whether all fans can be powered, printing `Possible` or `Impossible`. ($N, M \le 10^5$.)

Samples: Impossible / Possible / Possible.

## Answer

If $N \le 1$ the fan goes straight into the master. Otherwise one strip (the root) occupies the master slot and every other used strip plugs into a strip slot; using *all* strips is never worse, since each extra strip adds at least as many slots as the plug it brings. With $U = M$ used strips the slot accounting is:

- Total: the plugs ($N$ fans $+ M - 1$ non-root strips) must fit the strip slots: $\sum K_i - (M - 1) \ge N$.
- L-plugs (L fans plus non-root L strips) must fit the $M$ leftmost slots: this works out to $\#\{\text{non-root strips with plug} \ne L\} \ge \#\{L \text{ fans}\} - 1$, and symmetrically for R.

The only choice is the root strip, so try each strip as root (only its plug type matters) and check the two inequalities. These aggregate conditions are also sufficient: plug types nest (L-slots take L/A, R-slots take R/A, middle slots take A), so the counting conditions are exactly the flow-feasibility conditions, and an acyclic plugging order can then be arranged.

Verification: the counting model was checked against an exhaustive assignment search (every plug-to-slot assignment, with power traced through plug chains) on 4,000 random tiny instances, 0 mismatches; the C++ matches the model on 300 larger random instances; all three samples reproduce.
