# J061 Expiry Date

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J061). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given a download date (e.g. "27 Nov 2005") and a positive integer N, output the date N days later in the same format, under the Gregorian calendar (leap years divisible by 4, except centuries not divisible by 400).

## Answer

Convert the date to a serial day number (days-from-civil), add N, and convert back (civil-from-days); both conversions are exact integer arithmetic, so any N within the year range 1900–9999 works.

Validation: both samples reproduce, and 80 random dates with offsets up to 100,000 days agree with Python's datetime arithmetic. Nothing was submitted to the judge; solutions are written and tested locally only.
