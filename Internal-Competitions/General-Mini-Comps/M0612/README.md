# M0612 Happy

Source: [HKOI Online Judge — M0612](https://judge.hkoi.org/task/M0612) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Convert a Happy Markup Language document (one line, at most 10 KiB) to normal text. Labels [color] … [/color] (colour names are lowercase words) may nest and are guaranteed properly nested; normal text contains only alphanumerics and spaces. Strip all labels and all invisible text, preserving every other character exactly, including spaces. The special colour "invisible" hides its contents — except that, per the statement's own example, text inside a colour label nested within [invisible] is not invisible: visibility is governed by the innermost enclosing label.

Samples: `Yesterday [black]night … [invisible]and found a treasure haha I am so happy[/invisible][/black] then I woke up` → `Yesterday night I dreamt that I went to a rainforest then I woke up`; `[invisible]I[red]R[/red]I[/invisible]` → `R`.

## Answer

[solution.cpp](solution.cpp). One pass with a label stack: a text character is printed iff the stack is empty or its top is not "invisible". Judging uses the raw output (the task disables autofix), so no trailing newline is added. Verified on 200 randomly generated nested documents against an independent reference implementation, comparing byte-for-byte (trailing spaces included); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
