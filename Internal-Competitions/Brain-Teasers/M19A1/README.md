# M19A1 Christmas or Halloween?

Source: Internal Competitions / Brain Teasers — M19A1 Christmas or Halloween? (2019 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem — as printed, and as deduced

Input: two strings, an October date and a December date, each of the form Mdd (abbreviated month, two-digit day). Output "Christmas", "Halloween", or "April's Fool" if it is both. No decision rule is printed. The title is the classic programmer joke **Oct 31 = Dec 25** (31 in octal equals 25 in decimal), and the samples support generalising it: read the October day **in octal** and the December day in decimal, and compare — the larger value's holiday wins, and equality is "both":

- Oct31 Dec25 → 31₈ = 25 = 25 → April's Fool
- Oct30 Dec25 → 30₈ = 24 < 25 → Christmas
- Oct31 Dec24 → 31₈ = 25 > 24 → Halloween
- Oct25 Dec31 → 25₈ = 21 < 31 → Christmas

The filed program implements this comparison and reproduces all four samples. (October days containing the digits 8 or 9 have no octal reading; the page does not address them, and the program falls back to reading the digits positionally in base 8, which is only a guess for such inputs.)

File: `solution.cpp` (C++17).
