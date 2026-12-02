# NP2514 — 員工招聘 (employ)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2514). Time limit 1.000 s, memory 512 MB. File I/O: read from employ.in, write to employ.out. (The problem statement is © China Computer Federation.)

## Problem

n ≤ 500 applicants are interviewed one per day in an order p (a permutation). Day d has fixed difficulty s_d ∈ {0, 1}. The applicant on day d first counts the previous non-hires (rejected or given up): if that count is ≥ c_i he gives up; otherwise he is hired iff s_d = 1 (if s_d = 0 he is rejected). Count the permutations that hire at least m people, modulo 998244353.

## Answer

`solution.cpp` (C++20). The non-hire days split the calendar into blocks, block β being the days with exactly β previous non-hires. An H-day (a hire) in block β needs an applicant with c > β (an A-slot); a Q-day (s_d = 1, applicant gives up) in block β needs c ≤ β (a B-slot); an s_d = 0 day is a free slot taking anyone (the Z zero-days contribute a final factor of Z!). Sweep β upward, finalising blocks and processing applicants in increasing c at the same time: when block β is finalised, the applicants with c = β have just become available, they may take A-slots of earlier blocks (falling-factorial choices), and the block's B-slot, if any, must go to one of the still-unassigned processed applicants (whose count is derived from the state (block-start day d, β, A-slots taken a)). Q-endings for all source days are scattered with prefix sums; sentinel zero days appended after the real days finalise the trailing blocks and applicant groups.

## Verification

Both samples reproduced — including Sample 2 (n = 10), whose printed answer 2204128 the research pass could not verify by hand — and 200 random instances with n ≤ 8 match brute-force permutation enumeration. Runtime at n = 500 is about 1–1.5 s on this machine.
