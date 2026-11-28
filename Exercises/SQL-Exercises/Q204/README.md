# Q204 — Operators: Specialised computers

Source: https://judge.hkoi.org/task/Q204 · Checker: Column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Get the model and cpu_name of all computers whose SSD is larger than their HDD.
2. Get the model and cpu_name of all computers whose total storage is between 512GB and 1024GB inclusive. The total storage is the sum of SSD and HDD size.
3. Get the model and cpu_name of all computers with an Intel or AMD processor.
4. Get the model and cpu_name of all computers with an Intel or AMD processor and with 8 or more cores.

## Schema

Table `computer` (primary key `model`):

| Column | Type | Meaning |
|---|---|---|
| model | Character | Model of the computer |
| cpu_name | Character | Name of the CPU |
| cores | Integer | Number of CPU cores |
| ram | Integer | Size of RAM in GB |
| ssd | Integer | Size of the SSD in GB |
| hdd | Integer | Size of the HDD in GB |

Note: unlike Q203, the storage columns here are named `ram`, `ssd` and `hdd` (no `_gb` suffix), and the cpu_name values are shorter.

## Sample data

```
model, cpu_name, cores, ram, ssd, hdd
Bell 2000, Intel i3, 4, 8, 0, 512
Bell 3800, Intel i7, 8, 32, 1024, 1024
Nanovo X1, AMD 6600, 2, 10, 512, 1024
Nanovo X2, AMD 6600, 8, 32, 512, 1024
BananaBook Pro 14, Intel i7, 4, 32, 512, 512
BananaBook Pro 15, Banana C2 Pro, 10, 32, 512, 0
```

## Expected result (on the sample data)

Statement 1 (model, cpu_name): BananaBook Pro 15 / Banana C2 Pro.

Statement 2: Bell 2000 / Intel i3; BananaBook Pro 14 / Intel i7; BananaBook Pro 15 / Banana C2 Pro.

Statement 3: Bell 2000 / Intel i3; Bell 3800 / Intel i7; Nanovo X1 / AMD 6600; Nanovo X2 / AMD 6600.

Statement 4: Bell 3800 / Intel i7; Nanovo X2 / AMD 6600.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
