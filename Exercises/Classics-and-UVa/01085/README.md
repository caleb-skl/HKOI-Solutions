# 01085 — CML Validator

Source: https://judge.hkoi.org/task/01085 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

CML (Customised Markup Language) is a new markup language. A CML sentence is defined as follows:
- A letter is a lowercase English character.
- A sentence is a sequence of one or more letters, OR a sequence of one or more tagged sentences.
- A tag name is a sequence of one to three lowercase English letters.
- A tagged sentence is a sequence which consists of a "<", a tag name, a ">", a sentence, a "</", a tag name, a ">" where the two tag names are the same.
- A sentence must not contain any characters other than the letters and the symbols "<", ">" and "/".

For example, the following are valid CML sentences:
- "abc" is a valid sentence.
- "<y><abr>acad</abr>a</y>" is a valid sentence.

## Input

The input consists of a single line with length N.

## Output

Output "Yes" or "No" depending on whether the input is a valid CML sentence or not.

## Samples

Sample 1 input:
```
2
<cml>Document</cml>
</a>
```
Sample 1 output:
```
Yes
No
```

## Constraints

1 ≤ N ≤ 1000000.

## Subtasks

- Subtask 1 (20 points): N ≤ 100
- Subtask 2 (30 points): N ≤ 10^4
- Subtask 3 (50 points): N ≤ 10^6

## Notes

The page contradicts itself twice, and the archived program follows the samples and examples over the prose both times. First, the Input/Output sections describe a single line and a single answer, but the sample gives a leading count (2), two strings, and two answers — the program therefore reads a count followed by that many strings when the first line is such a count, and otherwise validates a single line. Second, the definition says a sentence is either letters only or tagged sentences only, yet the page's own valid example "<y><abr>acad</abr>a</y>" mixes a tagged sentence and a letter inside <y>, so mixed content is accepted; and the sample accepts "Document" with an uppercase D although a letter is defined as lowercase, so content letters may be upper or lower case (tag names remain one to three lowercase letters, as defined). Every tagged sentence must still have non-empty content, and tags must nest correctly.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
