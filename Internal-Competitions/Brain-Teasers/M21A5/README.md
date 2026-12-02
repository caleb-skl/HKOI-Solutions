# M21A5 lndIst1ngu1shable

Source: Internal Competitions / Brain Teasers — M21A5 lndIst1ngu1shable (2021 New Year Contest, author mario1209). 1.000 s / 256 MB.

## Problem — as printed, and as deduced

The page's only text is: "These are all the valid inputs of length 3. You may not assume that the input is one of them." The sample lists 17 of the 27 length-3 strings over {1, I, l} — the 10 missing ones (1Il, 1ll, IIl, Il1, IlI, Ill, lIl, ll1, llI, lll) are exactly those containing a run that is not a valid Roman numeral (IL…, LL…). The title is the key: the three characters are look-alikes with different values — the digit **1**, Roman **I** = 1, and **l** = Roman **L** = 50.

The deduced rule: split the string into maximal runs of {I, l} and single digits; read each run as a Roman numeral and replace it by its value; each digit 1 stays "1"; concatenate. This reproduces all 17 sample cases, e.g. 1lI → 1 + LI(51) = "151", lII → "52", 11l → "1150", l1l → "50150", III → "3", II1 → "21".

For runs that are not valid Roman numerals (which the page warns can occur) the filed program falls back to the additive value (I = 1, l = 50 per character); what the judge expects for those is nowhere stated, so this is a documented guess — on all valid inputs the two readings coincide.

File: `solution.cpp` (C++17).
