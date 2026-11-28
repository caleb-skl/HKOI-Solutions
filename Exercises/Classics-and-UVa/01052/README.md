# 01052 — Game of Life III

Source: https://judge.hkoi.org/task/01052 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In the year 2025, a deadly flu is present in Hong Kong. Since the flu has such a high death rate, you are requested to investigate the flu in order to prevent its spread. The flu has a weird property: all the patients are very close to each other (i.e. all of them are living in Hong Kong) and thus anyone can infect anyone in a day.

After an investigation by the doctors, a superstition is discovered: on any day, for any bad patient x, if there is an odd number of bad patients y such that the following is satisfied, then patient x will become good tomorrow, else it will remain bad. Similarly, if for any good patient x, if there is an odd number of bad patients y such that the following is satisfied, then patient x will become bad tomorrow, else it will remain good.

The following is satisfied if: If y > x, y - x is a composite number or if y < x, x - y is a prime number.

Write a program that outputs the situation after a number of days, given the current situation and how many days one wants to forecast.

## Input

The first line consists of two integers N and K, where N is the number of patients and K is the number of days to forecast. N ≤ 10^8, K ≤ 10^9. The second line consists of a string of length N consisting of 0 and 1, representing the initial situation of the patients, 1 means bad, 0 means good.

## Output

Output a string of length N consisting of 0 and 1, representing the situation of the patients after K days.

## Samples

Sample 1 input:
```
7 1
1111111
```
Sample 1 output:
```
1011100
```

## Constraints

N ≤ 10^8; K ≤ 10^9.

## Notes

The sample as printed on the judge page omits the second input line; the line `1111111` shown above is the initial situation implied by the story ("the doctors have just diagnosed the patients and confirmed all of them are bad"), and it does reproduce the sample output. The update rule is linear over GF(2): patient x flips exactly when the parity of qualifying bad patients is odd, and the parity splits into a suffix parity, a prime-distance part in both directions, and the right neighbour. The archived program simulates day by day with the whole state packed into one big integer (bit-parallel updates) and skips ahead when a state repeats (cycle detection), which handles large K whenever the orbit cycles reasonably soon; the dynamics have no short universal period (the period is already 868 for N = 30 and exceeds 5000 for N = 60), so the extreme stated bounds remain impractical for any direct simulation.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
