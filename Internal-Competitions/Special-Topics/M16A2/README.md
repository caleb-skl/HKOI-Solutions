# M16A2 MIPS 12-Hour Time

Source: Internal Competitions / Special Topics — M16A2 MIPS 12-Hour Time (2016 Misc CS Topics (IV) Mini Comp A, by microtony). MIPS assembly only, 1.000 s / 256 MB.

## Problem

Read a two-digit hour and a two-digit minute (one per line, 24-hour format; the page prints no explicit ranges) and output one line: the 12-hour clock hour without leading zero, a colon, the two-digit minute, a space, then AM or PM. The page's hint: midnight and noon are 12:00 AM and 12:00 PM. Samples: 12, 34 → "12:34 PM"; 20, 05 → "8:05 PM".

## Answer

PM iff hour ≥ 12; the printed hour is hour mod 12 with 0 mapped to 12; the minute is printed with an explicit leading zero when below 10. Validated on the real SPIM emulator: both samples plus 00:00 → 12:00 AM, 12:00 → 12:00 PM, 13:07 → 1:07 PM.

File: `solution.asm` (MIPS assembly, SPIM syscalls).
