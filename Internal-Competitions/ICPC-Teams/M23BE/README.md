# M23BE E.164

Source: [HKOI Online Judge — M23BE](https://judge.hkoi.org/task/M23BE) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given one dial-in code S (a `+` followed by 4 to 15 digits), decide which region it belongs to from the printed table, or output `Invalid`. The table: Italy +39 (landline: subscriber starts with 0 and has 6–12 digits in total; mobile: starts with 3 and has exactly 10 digits); Australia +61 (9 digits); Singapore +65 (8); Russia +7 except +76/+77 (10); Kazakhstan +76 or +77 (9); Japan +81 (10); Taiwan +886 (9 or 10); Iran +98 (10); Azerbaijan +994 (7). Region names must match the table's spelling and capitalisation exactly.

Samples: +85287654321 → Invalid (Hong Kong is only the format example, not a table row); +812020202020 → Japan; +76314159265 → Kazakhstan; +72718281828 → Russia; +8860123456789 → Taiwan; +812020 → Invalid; +393218000000 → Italy.

## Answer

[solution.cpp](solution.cpp) is a direct transcription of the table: longer initials are tested first, and the only genuine overlap — +7 versus +76/+77 — is resolved by the table itself (a code starting +76/+77 is judged by the Kazakhstan row only, never as Russia). Italy accepts exactly the two printed subscriber patterns; a subscriber starting with any other digit, or with the wrong length, is Invalid. Verified on all seven samples and 20 handcrafted edge cases (boundary lengths for every row, the Italy length-10 overlap of the two patterns, and +76/+77 codes that must not fall through to Russia).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
