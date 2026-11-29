# HKOI-Solutions

A complete archive of **every exercise on the [HKOI Online Judge](https://judge.hkoi.org)** — the full question and a reference answer for each task, organised exactly the way the judge organises them.

> **Purpose.** This repository is a study and reference archive. Answers are written to be read and learned from. **Nothing in this repository is submitted to the judge** — the judge account is used read-only, only to read the questions.

## What is inside

The judge hosts **1,894 tasks** in 5 sections and 26 groups (plus a small School Hosted set). Each task gets its own folder:

```
<Group>/<TaskID>/
├── README.md      ← the question: statement, input/output specification, samples, constraints
└── solution.py    ← the reference answer (Python)
    solution.sql   ← SQL tasks (Q-series / database tasks)
    solution.cpp   ← tasks that are C++-specific (the C-suffixed Learn tasks)
```

- **Programming tasks** are answered in **Python**, except the Learn tasks whose ID ends in `C`, which are C++ exercises and are answered in C++ (their `P` twins are answered in Python).
- **SQL tasks** (the Q-series) are answered in SQL, one query block per sub-question, exactly as the exercise is structured.
- Every question page links back to the original task on the judge.

## Index and progress

| Section | Group | Tasks | Posted |
|---|---|---:|---:|
| Learn | Basic Input/Output, Expressions, and Selection | 118 | 118 |
| Learn | Loops and Iteration | 82 | 82 |
| Learn | Strings and Characters | 75 | 75 |
| Learn | Arrays and Lists | 68 | 68 |
| Exercises | DSE Exercises | 53 | 53 |
| Exercises | SQL Exercises | 35 | 35 |
| Exercises | Level C | 37 | 37 |
| Exercises | Level B | 20 | 20 |
| Exercises | Level A | 30 | 30 |
| Exercises | Classics & UVa | 123 | 123 |
| External Competitions | IOI | 55 | 55 |
| External Competitions | NOI | 18 | 18 |
| External Competitions | APIO | 9 | 9 |
| External Competitions | Other Competitions | 4 | 4 |
| Internal Competitions | General Mini Comps | 293 | 72 |
| Internal Competitions | Mini Competition 0 | 59 | 0 |
| Internal Competitions | ICPC Mode (Teams) | 99 | 0 |
| Internal Competitions | Special Topics | 49 | 0 |
| Internal Competitions | Brain Teasers | 30 | 0 |
| Internal Competitions | Team Formation Test | 107 | 0 |
| Local Competitions | HKOI - Junior | 99 | 0 |
| Local Competitions | HKOI - Senior | 96 | 0 |
| Local Competitions | HKGOI | 18 | 0 |
| Local Competitions | CSP-J/S & NOIP | 159 | 0 |
| Local Competitions | La Salle-Pui Ching P.C. | 110 | 0 |
| Local Competitions | CityU HKSC | 42 | 0 |
| School Hosted | School Hosted | 6 | 0 |
| **Total** | | **1,894** | **799** |

Tasks are posted group by group, in the judge's own order, starting with the Learn section. The "Posted" column is updated with every batch.

## Conventions

- Folder names use the exact task ID from the judge (e.g. `D100`, `Q209`, `E1011P`, `NP2301`).
- Question text is reproduced faithfully, including input/output formats and sample data, so each folder stands on its own without visiting the judge.
- Answers favour clarity over golfing: straightforward code a student can follow, with no unnecessary tricks.
- Where a task was already solved on the judge in an earlier session (e.g. D100–D803, Q209, Q211), the accepted answer is the one archived here.

## Notes

- Six General Mini Comps tasks — M2331, M2332, M2333, M2334, M2341, M2342 — are omitted for now (29 Nov 2026) and skipped in the posting order; the sweep continues with M2343 onward.
- Three tasks (I1802, N1623, ZPE03) have a disabled Submit button on the judge; their questions are archived like the others.
- Duplicate titles exist on the judge (different IDs); every ID is archived separately, as on the site.
- All questions belong to their respective setters / the HKOI; this archive is for personal study.
