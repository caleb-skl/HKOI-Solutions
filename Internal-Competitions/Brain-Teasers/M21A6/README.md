# M21A6 HKOI Online Judge

Source: Internal Competitions / Brain Teasers — M21A6 HKOI Online Judge (2021 New Year Contest, author percywtc). 1.000 s / 256 MB.

## Problem — as printed, and as deduced

The page has no text under its INPUT/OUTPUT headings at all. The samples show the format: T, then T lines "HHMM Name", and the output is a greeting, "Good morning, Name!" / "Good afternoon, Name!" / "Good evening, Name!", chosen by the time of day. The samples pin down: morning at 0600 and 0808; afternoon at 1234, 1530 and 1659; evening at 0000, 0159, 1800, 2021, 2050 and 2359.

The filed program uses the conventional boundaries the samples are consistent with — morning 06:00–11:59, afternoon 12:00–17:59, evening 18:00–05:59 — which reproduces all 11 sample lines exactly. The early-morning boundary (between 0159, evening, and 0600, morning) is not pinned by any sample; 06:00 is the natural choice and is documented here as an assumption.

File: `solution.cpp` (C++17).
