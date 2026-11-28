# I1213 - Crayfish Scrivener

Source: HKOI Judge — IOI 2012 "Crayfish Scrivener" (External Competitions / IOI)

## Problem

This is a grader (function) task. Maintain a text under three operations:

- `Init()` — start with an empty text.
- `TypeLetter(L)` — append the letter L to the text.
- `UndoCommands(U)` — undo the last U commands, where commands are the TypeLetter and UndoCommands calls so far (GetLetter is not a command). Undoing an UndoCommands therefore redoes what it undid: the operation restores the text to what it was U commands ago, and is itself recorded as a new command.
- `GetLetter(P)` — return the letter at position P (0-indexed) of the current text; P is always valid.

On the judge the operations are called from C++/C/Pascal code; this archive exposes them as module-level functions in Python.

## Worked example (from the page)

Starting empty: TypeLetter(a), TypeLetter(b) gives "ab"; GetLetter(0) = 'a'; TypeLetter(d) gives "abd"; UndoCommands(2) gives "a"; UndoCommands(1) gives "abd" again (it undoes the undo); TypeLetter(e) gives "abde"; GetLetter(3) = 'e'; UndoCommands(1) gives "abd"; UndoCommands(5) gives "ab"; GetLetter(0) = 'a'; TypeLetter(c) gives "abc"; GetLetter(2) = 'c'; UndoCommands(2) gives "abd"; GetLetter(2) = 'd'.

## Constraints

At most 1,000,000 calls in total; the text length never exceeds 1,000,000.

## Answer

See `solution.py`. A persistent rope: each TypeLetter creates a node (letter, previous tail, length, binary-lifting ancestors); a history list stores the tail node after every command, so UndoCommands(U) simply appends the tail from U commands ago as the new tail, and GetLetter(P) climbs from the current tail to the ancestor of length P+1. Verified against the page's example and against a naive history model on random operation sequences.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2012 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
