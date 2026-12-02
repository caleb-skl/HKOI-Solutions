# J162 Time Zones

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J162). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Convert a time hh mm from time zone A to time zone B using the statement's table of ten zones and their UTC offsets: PST −8:00, MST −7:00, EST −5:00, GMT +0:00, MSK +3:00, IST +5:30, NPT +5:45, HKT +8:00, JST +9:00, ACDT +10:30. Only the time of day is output (the day shift is ignored).

## Answer

Work in minutes: result = (hh·60 + mm − offset_A + offset_B) mod 1440, printed zero-padded as "hh mm".

Validation: all three samples reproduce, and all 90 ordered zone pairs were checked against a direct minute computation at random times. Nothing was submitted to the judge; solutions are written and tested locally only.
