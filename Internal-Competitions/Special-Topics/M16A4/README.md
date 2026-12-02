# M16A4 MIPS Postfix Calculator

Source: Internal Competitions / Special Topics — M16A4 MIPS Postfix Calculator (2016 Misc CS Topics). MIPS assembly only, 1.000 s / 256 MB.

## Problem

Read a postfix expression character by character with syscall. Operands are single digits 0–9; operators are `+`, `-`, `*`. The input is guaranteed valid and all intermediate results fit in a signed 32-bit integer. Print the value of the expression as an integer. Samples: `345+*` → 27; `08-9-` → −17. The page prints no length limit and no whitespace rule; the samples are single tokens with no visible newline.

## Answer

A read-char loop (syscall 12): digits are pushed onto the hardware stack; an operator pops b then a and pushes a op b; any other character (newline, or SPIM's end-of-input marker — verified locally to be a newline code, never a digit/operator) ends the input, and the one remaining stack value is printed. Validated on the real SPIM emulator: both samples, with and without a trailing newline, plus 40 random generated expressions checked against a Python evaluator — all exact.

File: `solution.asm` (MIPS assembly, SPIM syscalls).
