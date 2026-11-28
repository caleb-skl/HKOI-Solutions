# Q351 — Pokemon Types

Source: https://judge.hkoi.org/task/Q351 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find the Pokedex ID of the Pokemon Pikachu.
2. Find the type(s) of the Pokemon Charmander.
3. Find the name(s) of the Normal type Pokemons.
4. Find the name(s) of the Pokemons that have both the Grass and Poison types.

## Schema

Table `pokemon` (primary key `pid`): pid (Integer, Pokedex ID), pname (Character).

Table `ptype`: pid (Integer, foreign key), tname (Character, type). A Pokemon can have 1 or more types.

## Sample data

```
pokemon (pid, pname):
1, Bulbasaur
4, Charmander
7, Squirtle
25, Pikachu
72, Tentacool
132, Ditto
133, Eevee

ptype (pid, tname):
1, Grass
1, Poison
4, Fire
7, Water
25, Electric
72, Water
72, Poison
132, Normal
133, Normal
```

## Expected result (on the sample data)

Statement 1 (pid): 25.

Statement 2 (type): Fire.

Statement 3 (pname): Ditto; Eevee.

Statement 4 (pname): Bulbasaur.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
