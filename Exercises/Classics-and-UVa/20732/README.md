# 20732 — Anagrams by Stack

Source: https://judge.hkoi.org/task/20732 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

How can anagrams result from sequences of stack operations? There are two sequences of stack operators which can convert TROT to TORT:

```
i i i i o o o o
i o i i o o i o
```

where i stands for Push and o stands for Pop. To solve this problem, generate the sequences of stack operations that transform the source word into the target word. The input to your program will be a pair of words: the first word is the source word, the second word is the target word. The source and target words are of the same length, consist of lower-case letters, are anagrams of each other, and are of length at most 20.

## Input

The input will be a pair of words, the first line being the source word, the second line being the target word. (Further pairs may follow until the end of input.)

## Output

For each input pair of words, output a list of the possible stack operation sequences that transform the source word into the target word. Each sequence is a sequence of stack operations, which are either Push (i) or Pop (o), output on a separate line with the operations separated by spaces. The sequences are output in lexicographical order. If there are no possible sequences, output nothing.

## Samples

Sample 1 input:
```
madam
adamm
```
Sample 1 output:
```
i i i i o o o i o o
i i i i o o o o i o
i i o i o i o i o o
i i o i o i o o i o
```

## Notes

This is UVa 732. The archived program depth-first enumerates the operation sequences, trying Push before Pop at every step (which yields lexicographic order, since 'i' < 'o'), and prunes a Pop unless the top of the stack is exactly the next character needed by the target word; the characters are pushed in source order and the popped sequence must equal the target. The sample's four sequences are reproduced exactly. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
