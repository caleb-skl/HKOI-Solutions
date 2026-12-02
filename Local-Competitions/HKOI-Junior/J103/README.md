# J103 Insect Galore

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J103). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Four insect kinds are active in different years: bees in odd years (2001, 2003, …); cicadae one year in three (2002, 2005, …); beetles two years in four (2001–2002, 2005–2006, …); butterflies one year at a time with hibernation gaps growing by a year each cycle (2001, 2003, 2006, 2010, …). Given the population of each kind, find the earliest year from 2010 on in which the total number of observable insects is maximal, and that total.

## Answer

The bee/cicada/beetle patterns have joint period 12, so their combined best is found in one window of 12 years from 2010. Butterfly years are a_k = 2001 + (k−1)(k+2)/2; their residues mod 12 repeat with period 24 in k, so the best butterfly-assisted total (and its earliest year) is found among the first 24 butterfly years from 2010. The answer is the better of the two candidates, earliest year on ties.

Validation: the sample reproduces (2017, total 7), and 120 random populations agree with a brute-force scan of every year from 2010 to 3000. Nothing was submitted to the judge; solutions are written and tested locally only.
