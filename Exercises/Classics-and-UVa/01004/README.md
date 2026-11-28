# 01004 — Decryption

Source: https://judge.hkoi.org/task/01004 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The 27 characters — space and the letters A to Z — are numbered by an *identity*, a permutation of 0 to 26: the i-th integer of the identity is the number assigned to the i-th character in the order space, A, B, ..., Z (with the plain identity 0 1 2 ... 26, space is 0, A is 1, ..., Z is 26). A message is encrypted by adding the key to the number of each character, modulo 27, and converting back to a character. Given the identity, an encrypted message and its key, decrypt the message (subtract the key, modulo 27).

## Input

The first line contains 27 integers: the identity. Each following line contains an encrypted message and its key (the key, an integer between 0 and 26 inclusive, is the last token on the line; the message itself may contain spaces). The list of messages runs to the end of the input.

## Output

For each encrypted message, output the decrypted message on its own line, enclosed in square brackets `[` and `]`.

## Samples

Sample 1 input:
```
0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26
STYE JWC 5
ROVVY 10
ILPJ 1
```
Sample 1 output:
```
[NOT VERY]
[HELLO]
[HKOI]
```

## Constraints

The identity is a permutation of 0–26; the key satisfies 0 ≤ key ≤ 26. No bounds on message length or count are stated on the page.

## Notes

On the page the sample input is typeset with the three message lines run together; read as separate lines (as archived here) it decrypts exactly to the sample output. Each message line is split at its last whitespace-separated token, which is the key — the message itself consists only of spaces and capital letters, so this is unambiguous.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
