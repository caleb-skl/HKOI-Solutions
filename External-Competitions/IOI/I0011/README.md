# I0011 - Palindrome

Source: HKOI Judge — IOI 2000 "Palindrome" (External Competitions / IOI). Time limit 1.000 s; memory limit 256 MB.

## Problem

Read one line (a string) and print "YES" if it reads the same forwards and backwards (case-sensitive), otherwise "NO".

## Samples

`dAb3bAd` → `YES`. The page's second sample pairs `Adb3bdA` with `NO`, but that string is itself a palindrome under the stated definition, so the archived program (which follows the definition) prints YES for it; the sample as served appears to contain a misprint.

## Answer

See `solution.py`: compare the line with its reverse.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
