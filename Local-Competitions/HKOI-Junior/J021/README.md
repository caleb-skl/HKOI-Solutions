# J021 Date Sorting

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J021). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Sort up to 100 dates given in the format "Day, Month Year" (e.g. "4, July 1981", years 1900–9999) into chronological order, printing the dates in the same format.

## Answer

Parse each line into (year, month, day) using the English month names, stable-sort by that key, and print the original lines unchanged.

Validation: the sample reproduces, and 40 random date lists agree with a datetime-keyed sort. Nothing was submitted to the judge; solutions are written and tested locally only.
