# J142 Magic Stones

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J142). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Process up to 10⁵ events: buy A stones, be gifted A stones, spend A stones (choosing freely which stones to spend), or query the maximum and minimum possible number of bought stones among those currently held.

## Answer

The set of achievable bought counts among the current holdings is always a single interval [lo, hi]: buying A shifts both ends up by A, a gift changes nothing, and spending A maps the interval to [max(0, lo − A), min(hi, total − A)] — from a holding with b bought stones one can end with any count in [max(0, b − A), min(b, total − A)], and these intervals join up over consecutive b, so the union is again an interval. A query prints hi then lo.

Validation: the sample reproduces, and 200 random event sequences agree with an explicit simulation of the achievable-count set. Nothing was submitted to the judge; solutions are written and tested locally only.
