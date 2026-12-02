# PL23G — GPT Intrusion

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL23G). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A submitted program of `N` lines (`1 ≤ N ≤ 1000`; each line `S_i` has `1 ≤ |S_i| ≤ 1000` characters *including* its end-of-line character; lines consist of printable ASCII, spaces and tabs) is suspected to be ChatGPT output. ChatGPT's output is truncated at exactly 500 characters, with the rest replaced by the sentence `As an AI model, my output is limited to 500 characters.` followed by an end-of-line character. Print `Yes` if the program is definitely ChatGPT-generated, otherwise `No`.

### Samples

A short six-line program (88 characters in total) → `No`. A 15-line program whose text reaches exactly 500 characters partway through line 15 (`        // Reads a str`) and continues with exactly the sentence → `Yes`. The same program with the sentence split by a newline after `As an AI model,` (16 lines) → `No`.

## Answer

`solution.cpp` (C++17). The text of the program is the concatenation of the `N` lines, each followed by `'\n'` (line lengths count the end-of-line character). It is definitely ChatGPT-generated iff the whole text has the exact form: 500 arbitrary characters, then the sentence, then one end-of-line, and nothing else. The sentence has 55 characters, so the check is: total length `= 500 + 55 + 1 = 556`, the substring starting at position 500 equals the sentence, and the last character is `'\n'`.

## Verification

The three samples reproduce (the sample programs were reconstructed from the rendered judge page; the deciding character counts were recomputed directly — the sentence is 55 characters, so a matching text totals 556, not 557). Synthetic boundary cases behave as required: a cut at exactly 500 (including mid-line) → `Yes`; a cut at 499, extra content after the sentence, or the sentence split by a newline → `No`.
