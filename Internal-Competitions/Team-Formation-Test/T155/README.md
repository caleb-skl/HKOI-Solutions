# T155 Barcode Scanner (samples)

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T155). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

This is the sample-harness companion of T154 Barcode Scanner: the judge data for this task consists of the published sample images for the same EAN-13 decoding problem (a 300×400 greyscale image in, digits 2–13 out, LCS-based scoring). The deliverable is the same decoder as T154, so solution.cpp here is identical to T154's.

## Answer

See T154's README for the full description of the three-stage decoder (scanline decoding on raw / column-averaged / Gaussian-smoothed variants, span decoding from the column profile, and an angle fan for rotated barcodes, with a consensus fallback). Against this task's own 18 sample images — two per subtask, files {1a..9b}.in with expected outputs in the matching .out files — the decoder reproduces the exact answer for subtasks 1, 2, 3, 4 and 6 (10 of 18). The .out files are the authority for the expected outputs; note that several of them differ from the values transcribed in the batch-13 research notes from the task page (e.g. 4a is 828282828284 and 7a is 787121200380 in the files). The subtask-5 perspective pair and the subtask 7–9 photographs remain undecoded beyond the partial-credit fallback, as documented in T154's README. Nothing was submitted to the judge; solutions are written and tested locally only.
