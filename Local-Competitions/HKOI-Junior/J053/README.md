# J053 Word Wrap

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J053). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Reformat an article to a maximum line width W: words keep their input order, are never split, are separated by exactly one space with no leading or trailing spaces, and paragraphs (blank lines in the input) stay separated by a blank line. As the page's worked example demonstrates, each line is filled greedily with as many words as fit.

Note on versions: the judge page rotated between two tellings of the story (a width-70 and a width-65 worked example) during research; the input/output specification and the sample were identical in both. The sample block as transcribed opens with a stray "6" before "70"; the coherent reading is W = 70 with N = 42 words, which reproduces the sample output exactly.

## Answer

Read W and N, then read the remaining lines as words with blank lines marking paragraph breaks. Wrap each paragraph greedily: keep adding the next word while it fits (current length + 1 + word length ≤ W), otherwise start a new line; print one blank line between paragraphs.

Validation: the sample reproduces exactly under the W = 70, N = 42 reading, and a property checker on 40 random articles confirms word order, paragraph structure, line widths and greedy maximality of every line. Nothing was submitted to the judge; solutions are written and tested locally only.
