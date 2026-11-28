# Q203 — Operators: Computer inventory

Source: https://judge.hkoi.org/task/Q203 · Checker: Column names: any; column order: must match; row order: must match

## Problem

Write 4 SQL statements:

1. Get all information about the computers with 8 or more cores.
2. Get all information about the computers whose SSD size is different from the HDD size.
3. Get the model, cpu_name, ram_gb and cores of the computers whose RAM size per CPU core is less than 4GB.
4. Get the model and total_storage (in GB) of BananaBook Pro 14. total_storage is the sum of the SSD size and the HDD size.

## Schema

Table `computer` (primary key `model`):

| Column | Type | Meaning |
|---|---|---|
| model | Character | Model of the computer |
| cpu_name | Character | Name of the CPU |
| cores | Integer | Number of CPU cores |
| ram_gb | Integer | Size of RAM in GB |
| ssd_gb | Integer | Size of the SSD in GB |
| hdd_gb | Integer | Size of the HDD in GB |

## Sample data

```
model, cpu_name, cores, ram_gb, ssd_gb, hdd_gb
Bell 2000, Intel Core i3-12100, 4, 8, 0, 512
Bell 3800, Intel Core i7-14700H, 8, 32, 1024, 1024
Nanovo X1, AMD Ryzen 7 8845HS, 2, 10, 512, 1024
Nanovo X2, AMD Ryzen 9 8945HS, 8, 32, 512, 1024
BananaBook Pro 14, Intel Core i7-14700H, 4, 32, 512, 512
BananaBook Pro 15, Banana C2 Pro, 10, 32, 512, 0
```

## Expected result (on the sample data)

Statement 1: the Bell 3800, Nanovo X2 and BananaBook Pro 15 rows in full.

Statement 2: the Bell 2000, Nanovo X1, Nanovo X2 and BananaBook Pro 15 rows in full.

Statement 3 (model, cpu_name, ram_gb, cores): Bell 2000 / Intel Core i3-12100 / 8 / 4; BananaBook Pro 15 / Banana C2 Pro / 32 / 10.

Statement 4 (model, total_storage): BananaBook Pro 14 / 1024.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
