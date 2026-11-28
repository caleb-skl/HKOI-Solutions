# 05021 — Luggage Consignment

Source: https://judge.hkoi.org/task/05021 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The following paragraph is extracted from the Luggage Regulations of KCR East Rail:
- Each passenger may carry one piece of luggage on board. If the total dimensions (length + width + height) of luggage add up to less than 170cm, there will be no charge.
- Passengers carrying luggage measuring 170-220cm should purchase a luggage ticket. Only one luggage ticket may be purchased by a passenger.
- Any luggage measuring more than 220cm should be consigned.
- Any luggage with any one side exceeding 130cm should be consigned.
- Any luggage's weight exceeding 30kg should be consigned.

Now, you are carrying one luggage and going to ShenZhen by train. The luggage is a rectangular box. You want to know whether it needs to be consigned. You know the volume of your luggage and it weighs less than 30kg. However, you don't know much about its dimensions. Some of the measurements (length, width, and/or height) may be missing, but you are sure that all sides are at least 10cm long. You have to determine, with the given data, whether it is possible to bring it on board without having to pay for consignment.

## Input

Input file will contain four integers on one line, separated by single spaces, which is the volume (V, in cm3), length (L, in cm), width (W, in cm) and height (H, in cm) of the luggage (1 ≤ V, L, W, H ≤ 1,000,000). If any of the above values were unknown, it would be indicated by the value −1. You always know the volume. You may assume that the input values are always consistent.

## Output

There are 3 possible outputs. If you are sure that the luggage need not be consigned, output "Carry it on board!". If you are sure that the luggage needs to be consigned, output "Pay for consignment!". Otherwise, output "Not sure!".

## Samples

Sample 1 input:
```
10000 10 50 -1
```
Sample 1 output:
```
Carry it on board!
```

## Constraints

1 ≤ V, L, W, H ≤ 1,000,000, with −1 marking an unknown dimension; every side is at least 10 cm.

## Notes

Since the weight is known to be under 30 kg, consignment is forced exactly when the total dimension exceeds 220 cm or some side exceeds 130 cm; the 170–220 cm band only requires a luggage ticket, so it still counts as "Carry it on board!". With one unknown side the volume determines it exactly (the sample: H = 10000 / (10 × 50) = 20). With two unknown sides of product P and known side a, a non-consigned assignment exists exactly when some W with max(10, P/130) ≤ W ≤ min(130, P/10) also gives a + W + P/W ≤ 220; with all three sides unknown, one exists exactly when 27V ≤ 220³ (the balanced cube minimises the total), and consignment is unavoidable-free exactly when V ≤ 13000. The archived program decides all cases with exact rational arithmetic. (The stated bound "1 ≤ V, L, W, H" contradicts the use of −1 for unknowns.) Footer on the page: "AGAMES 2002 Hong Kong Team Formation Test Problem 2".

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
