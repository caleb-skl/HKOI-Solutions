# 20357 — Let Me Count The Ways

Source: https://judge.hkoi.org/task/20357 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The U.S. coins include the following values: penny 1 cent, nickel 5 cents, dime 10 cents, quarter 25 cents and half-dollar 50 cents. There are many ways to produce change for a given amount. Determine in how many different ways a given amount of change can be produced. The order of the coins does not matter.

## Input

The input will consist of a single number between 0 and 99 inclusive. (The archived program answers every integer in the input, one per line of output.)

## Output

The output will consist of the appropriate statement from the selection below on a single line. The number m is the number your program computes, n is the input value.

- There are m ways to produce n cents change.
- There is only 1 way to produce n cents change.

## Samples

Sample 1 input:
```
17
```
Sample 1 output:
```
There are 6 ways to produce 17 cents change.
```

Sample 2 input:
```
4
```
Sample 2 output:
```
There is only 1 way to produce 4 cents change.
```

## Notes

This is the classic coin-change counting problem (UVa 357); the archived program precomputes the counts for all amounts up to the largest input with the standard denomination-by-denomination dynamic program. The statement's own example list of "4 ways to produce 6 cents" is garbled — it lists both "penny + nickel" and "nickel + penny" although order does not matter (the distinct ways for 6 cents are: six pennies, and one penny + one nickel — plus, as the page presumably intends, the same combinations counted once). The samples agree with order not mattering. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
