# D402 — Supermarket

Source: https://judge.hkoi.org/task/D402 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

ParkNCome supermarket Point of Sales: read a database of products, each with a 13-digit UPC barcode and a unit price with one decimal place. Then scan the barcodes in the customer's cart one by one (the same barcode may appear more than once), look each up, sum the prices, and display the total price. (Earlier loads on 28 Nov 2026 showed two other variants under this title: a name-and-price list with a tax rate and a $-formatted total, and a UPC check-digit validation task whose samples contradicted their own rule; the version archived here is the stable one seen on repeated loads.)

## Input

Line 1: N, the number of products. The next N lines each give a barcode and a unit price. Then a line with M, the number of items in the cart. The next M lines each give one barcode; every scanned product is guaranteed to exist.

## Output

Output the total price with one decimal place.

## Constraints

- 1 ≤ N ≤ 100
- 1 ≤ M ≤ 100
- 0.1 ≤ each price ≤ 100.0, with one decimal place
- Barcodes are distinct 13-digit numbers

## Samples

### Sample 1

Input:
```
3
4891234567890 6.5
4892345678901 3.4
4895555566666 18.9
2
4895555566666
4891234567890
```

Output:
```
25.4
```

### Sample 2

Input:
```
2
1234567890123 12.4
9876543210987 7.3
3
9876543210987
1234567890123
9876543210987
```

Output:
```
27.0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
