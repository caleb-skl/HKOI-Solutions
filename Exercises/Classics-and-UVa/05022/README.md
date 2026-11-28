# 05022 — Coins

Source: https://judge.hkoi.org/task/05022 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Suppose that you are going to take the minibus. The fare of your destination is 9.3 dollars. You have some coins in your pocket. You do not want to give coins to the bus driver too many times. So you want to give coins to the bus driver only once. However, if the coins you give to the bus driver are over 2 dollars more than the fare, the bus driver will not give you any change. If the amount of coins you give to the bus driver is over the fare but less than or equal to 2 dollars more than the fare, the bus driver will give you change. Now you want to give the minimum number of coins to the bus driver. You are not allowed to use a coin more than once. A coin that is given to the bus driver but returned as change is used once only. A coin that is given to the bus driver and not returned as change is used once only. If you give a coin to the bus driver but he returns it to you as change, it is still considered as used once.

Example: Suppose you have coins: 0.1, 1, 0.1, 1, 0.1, 0.2, 0.2, 0.1, 0.1, 5, 2, 0.5. A possible way is to give the coins: 1, 1, 0.2, 0.2, 0.5, 2, 5, and the bus driver will give you 0.1, 0.1, 0.1, 0.1, 0.2, 0.2, 0.5 as change. In this way, you give 7 coins to the bus driver, and you need to pay 10.7 dollars. You are only giving 1.4 dollars more than the fare, so the bus driver will give you 1.4 dollars change.

Given the bus fare and the coins you have, find the minimum number of coins you need to give to the bus driver.

## Input

The first line of the input contains a number F, indicating the bus fare. The second line contains an integer N, indicating the number of coins you have. The next N lines each contains a number, indicating the face value of each coin you have. You may assume that 0 < F ≤ 10^4. 0 < N ≤ 10^4. Each coin has a face value that is 0.1, 0.2, 0.5, 1, 2, 5 or 10. It is guaranteed that a solution exists.

## Output

If you need to give n coins to the bus driver, print n in the first line, followed by n lines, each containing a number indicating the face value of a coin you give to the bus driver. If there are multiple ways, output any of them.

## Samples

Sample 1 input:
```
9.3
0.1
1
0.1
1
0.1
0.2
0.2
0.1
0.1
5
2
0.5
```
Sample 1 output:
```
10
0.1
0.1
0.1
0.1
0.2
0.2
0.5
1
2
5
```

## Constraints

0 < F ≤ 10^4; 0 < N ≤ 10^4; coin values from {0.1, 0.2, 0.5, 1, 2, 5, 10}. Subtask 1 (25%): N ≤ 10. Subtask 2 (75%): no additional constraints.

## Notes

The archived program implements the rules as written: a hand-over is valid when its total T satisfies F ≤ T ≤ F + 2 and the driver can return the overpayment T − F from the coins handed over — equivalently, some sub-multiset of the handed-over coins sums exactly to F (the part the driver keeps). It minimises the number of coins handed over, computing this with a dynamic program over the seven denominations in tenths of a dollar (kept sum × change sum ≤ 20 tenths, fewest coins). The page's own numbers are not consistent with its rules, and this is flagged rather than hidden: (1) the worked example's given coins (1, 1, 0.2, 0.2, 0.5, 2, 5) sum to 9.9, not the stated 10.7, and its listed change sums to 1.3, not 1.4; (2) the sample output hands over 10 coins totalling exactly 9.3, but under the stated rules 6 coins suffice — 5, 2, 1, 1, 0.2, 0.1 sum to exactly 9.3 — so the printed sample is a valid hand-over but not a minimum one. The sample input as displayed also omits the N line promised by the Input section; the archived program accepts the input with or without it.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
