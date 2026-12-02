# J032 Narrow Range Broadband

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J032). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The town is a p × q grid of addresses (1 ≤ p, q ≤ 100). An xDSL server placed at an address can serve a client at (x_i, y_i) when the distance between them — measured along the streets, i.e. the Manhattan distance — is at most r. Each of the n ≤ 1000 clients pays v_i if served. Output one line "x_s y_s v_s": an address maximising the total income, and that income (any maximising address is accepted).

## Answer

Evaluate every address in the grid: sum the payments of clients within Manhattan distance r, keep the maximum (first in x-then-y order). Placing the server outside the grid can never help, since clamping an address into the grid never increases any distance to a client.

Transcription note: the first research pass at this page produced a garbled statement and sample (wrong header format, four wrong payment values, a two-line output) under which the sample answer was not even optimal. A focused re-read (enlarged screenshot, character by character, two identical loads) established the version above, whose sample is fully consistent — the page's own diagram sentence names the same server (5, 6), limit 4 and served clients (4, 6), (6, 9), (8, 5) totalling 150 + 99 + 250 = 499.

Validation: the corrected sample reproduces exactly ("5 6 499"), and 50 random instances agree with brute force over all addresses. Nothing was submitted to the judge; solutions are written and tested locally only.
