# M2214 Fluctuating Market

Source: [HKOI Online Judge — M2214](https://judge.hkoi.org/task/M2214) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

Process Q events over a multiset of owned items, each with a current value:

- `1 v` — buy an item of value v.
- `2` — sell the owned item with the greatest current value; output that value, or −1 if no item is owned.
- `3 x` — every owned item's value changes by x; any item whose value drops below 0 breaks and is removed. (An item at exactly 0 does not break.)

After all events, output the total value of the owned items.

Constraints: 1 ≤ Q ≤ 2×10^5; 1 ≤ v ≤ 10^9; 1 ≤ |x| ≤ 10^9.

## Sample

Input:
```
5
1 3
1 1
1 4
1 1
1 5
```
Output:
```
14
```

Input:
```
4
1 5
3 5
2
2
```
Output:
```
10
-1
0
```

Input:
```
9
1 5
1 7
1 8
3 -7
2
3 2
2
2
1 3
```
Output:
```
1
2
-1
3
```
(In the third sample, `3 -7` turns the values 5, 7, 8 into −2, 0, 1: the first item breaks, the one at exactly 0 survives, and the sells then return 1 and later 2.)

## Answer

[solution.cpp](solution.cpp) — Keep a global offset G, the sum of all type-3 adjustments so far. An item bought with value v when the offset was G₀ stores the base b = v − G₀; its current value is always b + G, so type-3 events never touch stored items. Two lazy heaps keyed by (base, unique item id) do the work: a max-heap whose top live item is the one sold by type 2, and a min-heap whose top live item is the next to break — after each type-3 event, purge live items with b + G < 0 (each item is purged at most once overall). Sold or broken items are skipped lazily through an alive flag. Maintaining the live count and the sum of live bases gives the final total as sumBase + count·G. Every operation is O(log Q) amortised; bases fit in int64 (|G| ≤ 2×10^14), and the running sum is kept in __int128 so no intermediate total can overflow.

Testing: all three samples match exactly; 3,000 random event sequences (Q ≤ 200, small values, frequent type-3 events of both signs, sells on an empty inventory) match a naive simulator that applies the events literally, including the final totals; targeted edge cases (value landing exactly on 0, everything breaking at once, |x| = 10^9) all pass; Q = 2×10^5 random events run in ~0.04 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
