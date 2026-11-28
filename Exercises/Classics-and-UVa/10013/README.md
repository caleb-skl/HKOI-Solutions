# 10013 — Turkish Roulette

Source: https://judge.hkoi.org/task/10013 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Turkish Roulette is a betting game that uses a roulette with S slots, each one numbered with an integer between -64 and 64. In each turn of the game players bet on B balls, each one also numbered from -64 to 64. For each of the B balls, exactly one player will bet on it.

After spinning the roulette, the dealer throws in the B balls sequentially. When the roulette stops, each ball is lodged over two (adjacent) slots. Notice that, as the figure illustrates, a ball occupies the space of two adjacent slots, and therefore there is room for at most floor(S/2) balls in the roulette.

Balls end up lodged in the same relative positions that they were thrown in the roulette. That is, if balls a, b and c are thrown in that sequence, they end up lodged such that, in clockwise direction, a is followed by b which is followed by c which is followed by a.

The value of a ball in a turn is calculated by multiplying the ball's number by the sum of the numbers of the two adjacent slots over which the ball is lodged. If a ball's value is positive, the player who bet on that ball receives that amount (the ball's value) from the dealer; if a ball's value is negative, the player who bet on that ball must pay that amount to the dealer. The profit of the dealer in a turn is the total amount received minus the total amount paid.

For example, in the figure above, the dealer pays 5.00 for ball numbered -1, pays 7.00 for ball numbered -7, receives 24.00 for ball numbered 12 and does not pay nor receive anything for ball numbered 3. Therefore, in this turn the dealer makes a profit of 12.00 (24 - 5 - 7); note that the dealer's profit in a turn may be negative (loss).

You will be given the description of the roulette, the description of the balls and the sequence in which the balls are thrown into the roulette. Write a program to determine the maximum profit that the dealer can make in one turn.

## Input

The first line of a test case contains two integers S and B which indicate respectively the number of slots in the roulette (3 ≤ S ≤ 250) and the number of balls used (1 ≤ B ≤ floor(S/2)). The second line of a test case contains S integers X_i, indicating the numbers associated to the roulette's slots, in clockwise direction (-64 ≤ X_i ≤ 64, for 1 ≤ i ≤ S). The third line of a test case contains B integers Y_i, indicating the numbers associated to the balls (-64 ≤ Y_i ≤ 64, for 1 ≤ i ≤ B), in the sequence the balls are thrown into the roulette (notice it is in this order that they end lodged in the roulette, in clockwise direction). The input must be read from standard input.

## Output

For each test case, your program must write one line of output, containing an integer indicating the maximum profit the dealer can make in one turn. The output must be written to standard output.

## Samples

Sample 1 input:
```
4 2
-1 0 2 -1
-1 1
```
Sample 1 output:
```
4
```

Sample 2 input:
```
5 2
3 2 -1 7 1
2 3
```
Sample 2 output:
```
-11
```

Sample 3 input:
```
7 3
-4 3 2 1 0 -4 -2
-10 0 1
```
Sample 3 output:
```
56
```

Sample 4 input:
```
4 2
0 2 3 0
-2 -2
```
Sample 4 output:
```
10
```

## Constraints

3 ≤ S ≤ 250, 1 ≤ B ≤ floor(S/2), −64 ≤ X_i, Y_i ≤ 64.

## Notes

The dealer's profit is −Σ Y_k · (slot pair sum under ball k), so maximising the profit means minimising that sum. The balls keep their throwing order around the circle and their slot pairs may not overlap, so the archived program tries each starting pair for the first ball and runs a dynamic program along the unwrapped circle (consecutive balls at least two pair-positions apart, the last ball at least two short of a full turn). The page never states how many test cases a file contains or how it ends; the program reads cases until the input is exhausted (a "0 0" line also stops it). This problem is the OBI problem "Roleta Turca".

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
