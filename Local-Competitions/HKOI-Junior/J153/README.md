# J153 Insert Delete

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J153). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Simulate a line editor that starts in Insert mode with the cursor at the beginning. In the key sequence, "I" toggles between Insert and Overtype mode, "D" deletes the character at the cursor, and any other key types its character: inserted at the cursor in Insert mode, or replacing the character at the cursor in Overtype mode (appending if the cursor is at the end). Output the final document. Lengths reach 10⁵.

## Answer

Split the document at the cursor into a left string (everything before the cursor, in order) and a right string stored reversed (its back is the character at the cursor). Every key press is then a push/pop at the ends of these two strings — O(1) amortised — and the answer is the left part followed by the reversed right part.

Validation: all three samples reproduce, and 300 random documents and key sequences agree with a naive list-based simulation. Nothing was submitted to the judge; solutions are written and tested locally only.
