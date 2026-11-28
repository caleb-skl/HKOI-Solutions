# I1312 - Art Class

Source: HKOI Judge — IOI 2013 "Art Class" (External Competitions / IOI)

## Problem

This is an output-only task: no program is submitted. There are 1,000 paintings, each in one of four styles (numbered 1 to 4). You are given 9 example paintings of each style. Classify all 1,000 paintings by style.

The paintings and examples are in the data file linked from the task page: https://judge.hkoi.org/user/files/IOI2013.zip (the page displays 4 examples per style; the file contains 9 per style). The data file is external to this repository, so no classification result is archived here.

Submission format, as printed on the page: a zip containing three files style1.txt, style2.txt and style3.txt, each with 1,000 lines of integers between 0 and 4. (Why three files, and what the value 0 means, is not explained on the page.)

Scoring, as printed on the page: if P percent of the paintings are classified correctly, the score is based on P (with full marks around P = 90). The page contradicts itself here: it states both that P >= 90 scores 100 points and that "you will score 10 + P instead, so maximum is 110".

## Answer

`solution.py` is a documented baseline classifier to run against the data file: it extracts simple style statistics from each image (channel means and spreads, a coarse colour histogram, dark-pixel fraction, edge density), represents each style by the centroid of its examples, and labels each painting with the nearest centroid. It writes its predictions to style1.txt, style2.txt and style3.txt as the page requests. Its feature/centroid mechanics were smoke-tested on synthetic images; it has not been run on the real data.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2013 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
