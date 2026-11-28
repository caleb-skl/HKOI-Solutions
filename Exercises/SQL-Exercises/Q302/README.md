# Q302 — Join: Scientific research grants

Source: https://judge.hkoi.org/task/Q302 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. List all scientists and the titles of the research projects they are leading. If a scientist is not leading any project, their project title should be NULL.
2. Find the names of all scientists who are not currently leading any research project.
3. The foundation has labs in several cities, and a city can have multiple labs. List the name of each scientist and the name of every lab in their city. If there is no lab in the city, the lab name should be NULL. (The page's wording drops a verb — "every lab they in the city"; the meaning is as paraphrased here.)
4. Provide a full report listing the name of every scientist, the title of the project they lead (if any), and the name of the lab where that project is conducted (if any). The list must include all scientists, even those without projects.

## Schema

Table `scientist` (primary key `scientist_id`): scientist_id (Integer), name (Character), city (Character).

Table `lab` (primary key `lab_id`): lab_id (Integer), name (Character), city (Character).

Table `project` (primary key `project_id`): project_id (Integer), title (Character), lead_scientist_id (Integer, foreign key), lab_id (Integer, nullable, foreign key).

## Sample data

```
scientist (scientist_id, name, city):
1, Marie Curie, Paris
2, Albert Einstein, Zurich
3, Isaac Newton, London
4, Rosalind Franklin, London

lab (lab_id, name, city):
101, Radium Institute, Paris
102, King's College Lab, London
103, Cavendish Laboratory, Cambridge

project (project_id, title, lead_scientist_id, lab_id):
11, Radioactivity Study, 1, 101
12, Photoelectric Effect, 2, NULL
```

## Expected result (on the sample data)

Statement 1 (name, title): Marie Curie / Radioactivity Study; Albert Einstein / Photoelectric Effect; Isaac Newton / NULL; Rosalind Franklin / NULL.

Statement 2 (name): Isaac Newton; Rosalind Franklin.

Statement 3 (name, name): Marie Curie / Radium Institute; Albert Einstein / NULL; Isaac Newton / King's College Lab; Rosalind Franklin / King's College Lab.

Statement 4 (name, title, name): Marie Curie / Radioactivity Study / Radium Institute; Albert Einstein / Photoelectric Effect / NULL; Isaac Newton / NULL / NULL; Rosalind Franklin / NULL / NULL.

## Notes

The judge rotates this task's dataset between page loads. An earlier variant seen on 28 Nov 2026 used a different schema and questions; the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
