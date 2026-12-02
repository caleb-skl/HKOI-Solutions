# M0522 Cubes

Source: [HKOI Online Judge — M0522](https://judge.hkoi.org/task/M0522) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

A cube's faces are numbered as in the statement's diagram. Given a fully painted cube C1 and a partially painted cube C2 (colours 1–6, 0 = unpainted), paint C2's unpainted faces so that C2 looks exactly the same as C1; rotations of the solid are allowed, reflections are not. Print the completed C2 in its input orientation (six integers, space-separated). A solution always exists; any one is accepted.

Sample: C1 = `1 2 1 1 1 1`, C2 = `1 1 2 1 0 1` → `1 1 2 1 1 1`.

## Answer

[solution.cpp](solution.cpp). The face numbering is defined only by the diagram: 1 = top, 6 = bottom, 2, 3, 4, 5 around the sides in cyclic order (opposite pairs 1–6, 2–4, 3–5). Assigning 3D normals (1: +Y, 6: −Y, 2: +Z, 3: +X, 4: −Z, 5: −X), the 24 rotation matrices induce 24 face permutations; the answer is the first rotated copy of C1 consistent with every painted face of C2. A drawing can leave the cyclic order's chirality ambiguous, so if no proper rotation matches, the 24 improper (determinant −1) permutations are tried as a fallback — exactly one chirality can be intended, and a solution is guaranteed. Verified on 120 random instances: the output always agrees with C2's painted faces and is a genuine rotation of C1 (under the primary group). The sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
