# I1322 - Robots

Source: HKOI Judge — IOI 2013 "Robots" (External Competitions / IOI)

## Problem

There are A weak robots and B small robots, and T toys. Weak robot i can carry any toy whose weight is less than X[i]; small robot j can carry any toy whose size is less than Y[j]. Use all the robots and assign every toy to a robot that can carry it. Minimise the maximum number of toys carried by any single robot, and output that minimum; output -1 if some toy can be carried by no robot.

Note: the HKOI page phrases the goal as "the smallest possible number of robots needed" with each robot carrying "at most 3 toys", which is inconsistent with its own samples (sample 1 has 10 toys and answer 3, but 3 robots carrying at most 3 toys each could hold at most 9). The samples match the original IOI objective above, which is what is archived here.

## Input

The first line gives A, B and T. The second line gives the A values X[i]; the third line gives the B values Y[j]. Each of the next T lines gives a toy's weight W and size S.

## Output

One integer: the smallest possible maximum load, or -1.

## Samples

Input:

```
3 2 10
6 2 9
4 7
4 6
8 5
2 3
7 9
1 8
5 1
3 3
8 7
7 6
10 5
```

Output:

```
3
```

(One optimal assignment gives the weak robots loads with toys (4,6), (2,3) / (5,1) / (8,5), (7,9), (8,7) and the small robots (1,8), (3,3) / (7,6), (10,5): loads 2, 1, 3, 1, 3. A maximum load of 2 is impossible: the toys (7,9) and (8,7) both fit only the X = 9 robot, the toy (10,5) fits only the Y = 7 robot, and (8,5) then has nowhere to go.)

Input:

```
2 1 3
2 5
2
3 1
5 3
2 2
```

Output:

```
-1
```

(The toy (5, 3) fits no robot: no weak limit exceeds 5, and the only small limit, 2, does not exceed 3.)

## Constraints

A, B up to 100,000; T up to 1,000,000; limits, weights and sizes up to 10^9.

## Answer

See `solution.py`. Feasibility for a candidate maximum load C is checked greedily (weakest robots first: each weak robot collects every untaken toy it can carry and keeps up to C of them, preferring the largest sizes, which are hardest for the small robots; then the small robots likewise keep the largest weights), and C is binary-searched. Verified against brute-force matching on hundreds of small random cases.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2013 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
