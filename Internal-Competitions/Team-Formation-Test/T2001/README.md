# T2001 Alarm Clock

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2001). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N recurring alarms (N ≤ 11520), each with a time hh:mm and a day option — one weekday, or "Weekdays" (Monday–Friday). Q queries (Q ≤ 300000) each give a day d and time hh:mm; the user falls asleep at hh:mm:30 on day d. For each query, output the first alarm ring strictly after that moment, as "hh mm Day".

Note: the judge page rotates between two variants of this task. The variant archived here is the one seen last across ten loads (the recurring-alarms problem above, all four of its samples reproduced exactly). The other variant, seen once, is a single-alarm snooze problem with eight integer inputs; only its three samples could be recorded (10 00 1 90 2 1 1 1 → 10:02 / 11:32 / 13:02; 9 58 0 90 5 3 2 2 → 10:03 / 11:33 / 13:03; 23 59 1 25 1 2 1 1 → 00:00 / 00:25 / 00:50), and its full statement was not recovered, so it is documented here rather than solved.

## Answer

Mark every ringing minute in a boolean week array (7 × 1440 = 10080 slots; a "Weekdays" alarm marks five slots). Build a next-set-slot array over two weeks so each query is O(1): the first candidate minute is the query day at minute hh·60+mm+1 (sleeping at :30 means that minute's :00 ring has passed), and the answer is the next marked slot, wrapping into the following week. Nothing was submitted to the judge; solutions are written and tested locally only.
