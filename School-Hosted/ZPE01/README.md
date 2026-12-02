# ZPE01 Career Talk

Source: School Hosted, ZPE01 (https://judge.hkoi.org/task/ZPE01). Time limit 1.000 s, memory 256 MB. (The problem statement is © SKH Tsang Shiu Tim Secondary School.)

## Problem

An interactive-style program for a careers talk open to F.5A and F.6A students. It prompts `Form(1-6)?` and reads an integer form; if the form is outside 1–6 it prints `Invalid form. Program terminated.` and stops. Otherwise it prompts `Class(A-E)?` and reads a single character; if the class is outside A–E it prints `Invalid class. Program terminated.` and stops. Otherwise it prints `You are in F.{form}{class}.` followed by `You are welcome to the talk.` for F.5A and F.6A only, or `You cannot join the talk.` for every other class. (The welcome rule is stated only by the opening sentence and the samples — sample 5 confirms F.5B cannot join, so it is 5A only, not all of F.5. Whether a lowercase class letter is valid is unspecified; the program follows the prompt and accepts A–E only.)

## Answer

Python program implementing the prompt/validate flow exactly as the five samples show.

Verification: all five printed samples reproduce exactly (invalid form, invalid class, F.4C cannot join, F.6A welcome, F.5B cannot join).
