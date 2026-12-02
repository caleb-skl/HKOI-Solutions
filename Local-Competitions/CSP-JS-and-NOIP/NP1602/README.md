# NP1602 回文日期 (Palindrome Dates)

Source: CSP-JS-and-NOIP group, NP1602. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1602 — file I/O: `date.in` / `date.out`. Limits: 1 s, 512 MB.

## Problem

A date written as an 8-digit string `YYYYMMDD` is palindromic when the string reads the same forwards and backwards. Given two genuine dates $\text{date}_1 \le \text{date}_2$ (years 1000–9999), count the genuine calendar dates in the inclusive interval whose 8-digit form is a palindrome.

Samples: the year 2011 contains exactly 1 (20111102); 20000101–20101231 contains 2 (20011002 and 20100102).

## Answer

A palindromic date is determined by its year: `MMDD` must be the digit-reversal of `YYYY`. Enumerate all 9000 years, form the candidate, check it is a real date (month 1–12, day within the month, with the Gregorian leap rule for February), and count the candidates lying between the two given dates.

Verification: both samples reproduce, including the explanations' enumerations.
