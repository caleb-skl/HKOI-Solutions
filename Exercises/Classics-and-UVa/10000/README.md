# 10000 — Somebody Save the Prince

Source: https://judge.hkoi.org/task/10000 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A prince is trapped in a cube. Actually, the cube is 3 x 3 x 3 cube which is formed by 27 small cubes, each of which bears a letter. This is the bird's eye view of the cube (top layer, back to front: C F I / B E H / A D G; middle layer: L O R / K N Q / J M P; bottom layer: U X A / T W Z / S V Y).

The prince's friend, the knight, cannot enter the cube. He has to tell the prince the password so that the prince can escape. The password is hidden in the cube in a very interesting way: The knight is given a list of words, such as 'MY' and 'IN'. The word 'MY' can be found in the cube because 'M' and 'Y' are adjacent to each other (laterally or diagonally, in the same layer or in adjacent layers). Furthermore, if a word consists of more than two letters, they must form a straight line. For example, if the word is 'IN', the letter to keep is 'S'. You are required to find the password by checking the list of words. You are given a list of words. For each word in the list, you should try to find it in the cube. If it is not in the cube, ignore it. If it is in the cube, you should find the letter before the first letter of the word or the letter after the last letter of the word, along the direction of the word. For example, 'MY' is at the front of the cube, and the letter after the last letter of the word is 'A'. Therefore, the letter to keep is 'A'. Similarly, if the word is 'IN', the letter to keep is 'S'. If the word is at the edge of the cube, so that there is no letter before the first letter of the word, you should find the letter after the last letter of the word; if there is no letter after the last letter of the word, you should find the letter before the first letter of the word. If a word can be found in the cube in more than one place, choose the one whose letter to keep is lexicographically smallest. If a word can be found in the cube in more than one way with the same letter to keep, choose any one of them. Ordering the letters found according to the original list gives the password. The knight knows that the word list will be given in the order of the password. You may assume that at least one of the words can be found in the cube.

## Input

The input consists of multiple lines. The first line contains two integers n and m, which are the number of words in the list and the length of the cube's side, respectively. The second line contains n words. The words are separated by a single space. Each word consists of capital letters. Then m x m lines follow, which are the letters in the cube. The first m lines are the letters in the first layer (the top layer), the next m lines are the letters in the second layer, and so on. The first line in each layer is the back row of the layer, and the last line in each layer is the front row of the layer. In the input, each line contains m letters, and they are separated by commas. The length of each word is at most m. The words in the list are distinct.

## Output

Output the password.

## Samples

Sample 1 input:
```
5,3
MY SO IN WE BE
CFI,BEH,ADG
LOR,KNQ,JMP
UXA,TWZ,SVY
```
Sample 1 output:
```
ASH
```

## Constraints

Each word has length at most m; the words are distinct; at least one word can be found in the cube.

## Notes

For each word the archived program tries every starting cell and all 26 directions (the cells of a word of length ≥ 2 must be collinear and equally spaced, which the direction walk enforces; a 2-letter word is any adjacent pair). The letter to keep is the letter immediately before the word's first letter along the direction, if that cell is inside the cube; otherwise the letter immediately after the word's last letter; a placement with neither cell inside yields nothing. Among all placements of a word, the one whose kept letter is lexicographically smallest wins. In the sample: MY → A (the cell before M, continuing the M→Y direction backwards, is the A at the top layer's front-left), IN → S (no cell before I, so the cell after N is used), SO and WE do not occur, BE → H. The sample input prints each layer's three rows run together on one line ("CFI,BEH,ADG"); the archived program simply reads the m³ letters in order (layer by layer, back row to front row), so both layouts work.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
