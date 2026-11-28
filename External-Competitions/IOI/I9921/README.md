# I9921 - Traffic Lights IOI

Source: HKOI Judge — IOI 1999 "Traffic Lights" (External Competitions / IOI). Time limit 1.000 s; memory limit 256 MB.

## Problem

N junctions (2 ≤ N ≤ 150) are joined by M two-way roads (M ≤ 5,000) with given travel times. Each junction has a traffic light cycling between blue and purple: it starts with colour C_i, keeps that colour for r_i seconds (the remaining time of the initial colour), then alternates, blue phases lasting t_iB seconds and purple phases t_iP seconds. You start at junction 1 at time 0 and may traverse a road only if the lights at both ends show the same colour at the moment of departure; waiting is allowed, and arriving exactly at a colour change counts as the new colour. Output the earliest arrival time at junction N and one fastest route.

## Sample

With 4 junctions (lights `B 2 16 99`, `P 6 32 13`, `P 2 87 4`, `P 38 96 49`) and 5 roads (1–2: 4, 1–3: 40, 2–3: 75, 2–4: 76, 3–4: 77), the answer is `127` via `1 2 4` (depart junction 1 at time 2 when both lights are purple, reach junction 2 at 6, wait until both are blue at 51, arrive at 127). The fetched sample input carried a stray extra first line; the reading above is the one consistent with the junction and road counts and the stated answer.

## Answer

See `solution.py`: time-dependent Dijkstra where the cost of an edge is the earliest departure time at or after arrival with matching endpoint colours (found by stepping through the two lights' colour-change instants), plus the travel time; waiting makes the network FIFO, so Dijkstra is valid. Verified on the sample and against a time-expanded Dijkstra brute force on random small networks.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
