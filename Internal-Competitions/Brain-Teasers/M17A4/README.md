# M17A4 Halting Problem

Source: Internal Competitions / Brain Teasers — M17A4 Halting Problem (2017 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem

Alice claims to have written a program that solves the halting problem. Input: Alice's code (length less than 300, in units the page does not define — the printed sample code is well over 500 characters; guaranteed compilable by some compiler). Output "Yes" or "No": is her programme correct? The sample's code leaves its `halt` function as a "// to do" stub, and the page notes she forgot to implement it, so the sample answer is No.

## Answer

The answer is **always No**, for every possible input: the halting problem is undecidable, so no programme that claims to solve it can be correct, whatever the code contains — an unimplemented stub is merely the sample's particularly obvious defect. The filed program ignores its input and prints "No".

File: `solution.cpp` (C++17).
