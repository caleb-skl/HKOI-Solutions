# I0921 - Garage

Source: HKOI Judge — IOI 2009 "Garage" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

A garage has N spaces (numbered 1..N) with rates R_s dollars per kilogram. M cars with weights W_k arrive and depart in a given order of 2M events (+i = car i arrives, -i = car i departs). An arriving car takes the smallest-numbered free space, or queues FIFO if none is free; when a space is freed, the first queued car takes it. Parking costs weight x rate, independent of duration. Output the total revenue.

Input: N and M (1 <= N <= 100; 1 <= M <= 2,000); N lines of rates; M lines of weights; then 2M event lines. (A different "buying garages" story appeared on some page loads under this title, with data that does not fit its own stated format; the version above is the stable one and matches both samples' explanations.)

## Samples

Input `3 4`, rates 2, 3, 5, weights 200, 100, 300, 800, events 3, 2, -3, 1, 4, -4, -2, -1 gives output `5300` (600 + 300 + 400 + 4000). Input `2 4`, rates 5, 2, weights 100, 500, 1000, 2000, events 3, 1, 2, 4, -1, -3, -2, -4 gives output `16200` (5000 + 200 + 1000 + 10000, with cars 2 and 4 queueing as the page explains).

## Answer

See `solution.py`: direct simulation with a min-heap of free spaces and a FIFO queue.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
