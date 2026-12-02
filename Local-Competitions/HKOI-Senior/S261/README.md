# S261 Tribal Occupation

Source: HKOI judge, Local Competitions — HKOI Senior (judge.hkoi.org/task/S261). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Flags of two tribes stand at increasing positions on a line of M cells; each flag claims the cells from its position up to just before the next flag (the last flag claims up to cell M). You may move at most one Red flag to any empty cell. Maximise the Red tribe's total territory.

## Answer

Let len[i] be the segment lengths and R0 the current Red total. Removing a Red flag loses its segment when the previous flag is Blue (or it is the first flag), and is free when the previous flag is Red (the segment stays Red). Inserting the flag gains P₁ − 1 before the first flag, or len[i] − 1 inside a Blue segment; when the removed flag's predecessor is Blue, the merged Blue segment offers len[j−1] + len[j] − 1 instead. The answer is the maximum over not moving and over every Red flag j of the corresponding total (a single Red flag is best moved to cell 1, claiming all M cells).

Validation: all three samples reproduce, and 313 random small instances agree with brute force over every removal and insertion cell. Nothing was submitted to the judge; solutions are written and tested locally only.
