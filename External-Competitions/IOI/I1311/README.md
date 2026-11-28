# I1311 - Dreaming

Source: HKOI Judge — IOI 2013 "Dreaming" (External Competitions / IOI)

## Problem

Serpent lives in a land of N billabongs joined by M trails, each with a travel time. The trails form a forest (some billabongs may be unreachable from others). Serpent's father will build new trails, all of the same travel time L, between billabongs in different components, until the whole land is connected. Serpent may choose where the new trails go. He wants to minimise the longest possible journey between any two billabongs in the final network (the diameter of the resulting tree). Output that minimum possible diameter.

## Input

The first line gives N, M and L. Each of the next M lines gives a trail: two billabongs (numbered 0 to N-1) and its travel time.

## Output

One integer: the minimum possible diameter after connecting the forest optimally with trails of length L.

## Sample

Input:

```
12 8 2
0 8 4
8 2 2
2 7 4
5 11 3
5 1 7
1 3 1
1 9 5
10 6 3
```

Output:

```
18
```

The four components have diameters 10, 15, 3 and 0, and radii 6, 10, 3 and 0; connecting the centres gives max(15, 10 + 6 + 2, 6 + 3 + 4) = 18.

## Constraints

N up to 100,000; the given trails form a forest.

## Answer

See `solution.py`. For each tree it computes the diameter and the radius (the minimum eccentricity, attained at a centre on a diameter path, using distances from the two diameter ends). With radii sorted decreasingly r1 >= r2 >= r3, the answer is max(largest diameter, r1 + r2 + L, r2 + r3 + 2L), dropping terms that need more components than exist. Verified against exhaustive search over all connection schemes on small forests.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2013 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
