# M21A2 code.zip

Source: Internal Competitions / Brain Teasers — M21A2 code.zip. 1.000 s / 256 MB.

## Problem — as printed

No description at all. Input: T, then T 5-digit numbers (leading zeros possible). Output per case: a 2-capital-letter string. Despite the title, the page mentions no file and has no attachment or download link — the mapping evidently lived in a `code.zip` distributed with the original training-camp task and not preserved on the judge page.

## Why this is filed documentation-only

The two printed samples follow **different, incompatible rules**, so no single rule fits the page:

- Sample 1 (10 cases) is exactly "A1Z26 on the first two digits" (1→A, …, 9→I, 0→Z): 00000→ZZ, 11111→AA, 12345→AB, 23456→BC, 34567→CD, 45678→DE, 56789→EF, 67890→FG, 78901→GH, 89012→HI.
- Sample 2 (20 cases) is exactly "US state abbreviation of the ZIP code": 14837→NY, 51053→IA, 97346→OR, 88250→NM, 28215→NC, 67733→KS, 88081→NM, 74959→OK, 38756→MS, 93631→CA, 35040→AL, 61276→IL, 46310→IN, 35446→AL, 80218→CO, 23924→VA, 14561→NY, 14080→NY, 54436→WI, 11355→NY (each verified as a real ZIP in that state).

The rules conflict head-on at 12345 — a real ZIP (Schenectady, NY) whose sample output is AB, not NY. With the defining file lost and the samples contradictory, any program filed here would be a guess between two rules that each fit only part of the evidence; following the archive's treatment of other lost-specification tasks (e.g. M23D1/M23D2), this task is documented rather than solved.
