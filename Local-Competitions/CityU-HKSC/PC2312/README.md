# PC2312 Zodiac Signs

Source: CityU-HKSC group, PC2312. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2312 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Given $N \le 1000$ birthdays in the format `Mar 08`, count how many fall under each of the 12 zodiac signs, using the date ranges printed in the statement (Aries: Mar 21 – Apr 19, …, Capricorn: Dec 22 – Jan 19, …, Pisces: Feb 19 – Mar 20), and print `Name: count` for each sign in the statement's order.

Sample: `Mar 08`, `Aug 07`, `Feb 29` give Leo: 1, Pisces: 2, and 0 for the other ten signs.

## Answer

Convert each date to a day ordinal (February counted with 29 days, since Feb 29 is a valid input). Each sign starts on a fixed date; a date belongs to the sign with the largest start ordinal not exceeding it, defaulting to Capricorn — which covers both the start of the year (before Aquarius starts on Jan 20) and the end (from Dec 22), matching Capricorn's wrapped range.

Verification: the sample reproduces; 30 random birthday lists match an independent range table transcribed from the statement (including the wrapped Capricorn range).
