# M25E2 MIPS Greeting Message

Source: [HKOI Online Judge — M25E2](https://judge.hkoi.org/task/M25E2) · Standard I/O, MIPS assembly only · Time limit 1.000 s · Memory limit 256 MB · Special Topics.

## Problem

Read H (0–23), M (0–59) and a username S (letters only, length ≤ 20), one per line, and print the judge home page's greeting: "Good morning, S!" for 4:00–11:59, "Good afternoon, S!" for 12:00–17:59, "Good evening, S!" otherwise. Samples: 8:08 Katie → "Good morning, Katie!"; 1:59 Tony → "Good evening, Tony!".

## Answer

[solution.asm](solution.asm) — read H and M with syscall 5, the username with syscall 8, strip the trailing newline the read leaves in the buffer, branch on H alone (the stated ranges align with hour boundaries), and print prefix, name and "!" with syscall 4. Verified on all five samples and the boundary times 3:59, 4:00, 11:59, 12:00, 17:59, 18:00, 0:00 and 23:59 with a local MIPS interpreter, and cross-checked on the SPIM emulator itself (the task page does not specify a dialect).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
