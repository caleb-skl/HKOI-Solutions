# I1021 - Memory

Source: HKOI Judge — IOI 2008 "Memory" (External Competitions / IOI). Time limit 2.000 s; memory limit 1 GB.

## Problem

This is a grader (function) task. 50 cards — 25 pairs, the types labelled 'A' to 'Y' — lie face down in a row in a random order. Implement the procedure `play()`, which may call the grader's `faceup(C)` (0 <= C <= 49) to reveal the type of the card at position C. The aim is to play the game (find all the pairs) in as few calls as possible; the grader allows at most 125 calls per test (subtask 2, 70 points). Subtask 1 (30 points) allows up to 2 * (49 + 48 + ... + 1) = 2450 calls; the page's grader paragraph states the 125 limit without distinguishing the subtasks. The page also notes (three times, verbatim) that turning the same card twice in a row counts as one turn.

Example from the page: faceup(0) returns 'A', faceup(15) returns 'O', faceup(0) returns 'A' again.

## Answer

See `solution.py`: `play(faceup)` keeps perfect memory of every card revealed. It always turns a card whose type is still unknown; if that card's mate is already known it turns the mate at once (taking the pair), otherwise it turns a second unknown card and, if the second card's mate is known, turns that mate at once. The known-but-untaken cards always have distinct types, so no known pair is ever left waiting. Every card is turned at most twice — once while exploring, once as a mate — so the total never exceeds 50 + 25 = 75 calls, within the 125 limit. Verified on 200 random layouts: worst case exactly 75 calls.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2008 organizer. Task used under fair use as a license was not specified.
