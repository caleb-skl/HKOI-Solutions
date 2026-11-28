# 01013 — Internet Usage Bills

Source: https://judge.hkoi.org/task/01013 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

An ISP has two plans. Plan A: $50 basic fee per month, every minute costs $0.35, no free minutes. Plan B: $80 basic fee per month, 100 free minutes, then $0.25 per minute. The input gives, for each customer, the number of free minutes and the per-minute charge after the free minutes (from which the plan, and hence the basic fee, is identified), and a list of connection records with start and end date/times (DDMMYY and HHMMSS). The time used in each connection is rounded up to the nearest minute. A customer's bill is the basic fee plus the charge for the minutes used beyond the free minutes.

## Input

The first line contains C and D: the number of customers and the number of connection records. The next C lines give: account number (8 digits), number of free minutes, charge per minute. The next D lines give: account number, starting date, starting time, ending date, ending time of a connection. Each connection lasts less than one day.

## Output

The output has C + 2 lines: the header 'Account Number', 'Time Used', 'Amount' (see the sample for the exact layout), a line of '*' characters, then one line per customer in ascending account-number order with the account number, the total time used in minutes and the amount to be paid (2 decimal places).

## Samples

Sample 1 input:
```
5 7
12345678 0 0.35
23456789 100 0.25
34567890 0 0.35
56789012 100 0.25
45678901 0 0.35
23456789 090396 024530 090396 024630
12345678 090396 043010 090396 043120
56789012 100396 230000 110396 010000
34567890 110396 151000 110396 151100
45678901 200396 122025 200396 122545
12345678 220396 000001 220396 000101
12345678 250396 202020 250396 202520
```
Sample 1 output:
```
Account Number   Time Used         Amount
*****************************************
12345678   8               52.80
23456789   1               80.00
34567890   1               50.35
45678901   6               52.10
56789012   120             85.00
```

## Constraints

No bounds are stated on the page.

## Notes

Two things the page leaves implicit, resolved from the sample: the basic fee is not in the input file at all — it is inferred from the plan (0 free minutes → Plan A's $50; 100 free minutes → Plan B's $80) — and the exact column layout of the bill lines is only shown by the sample (account, three spaces, minutes, then the amount ending at column 32; header and rule line are 41 wide). Rounding up is applied per connection, as the statement says ("the time used in each connection is rounded up"); the sample's totals are consistent with that reading.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
