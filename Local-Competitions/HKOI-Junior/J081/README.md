# J081 Simple Calculator

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J081). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Evaluate N statements of the form VARIABLE = EXPRESSION, where an expression is a VALUE, VALUE+VALUE or VALUE−VALUE, and a VALUE is a single capital-letter variable or an integer literal (possibly negative, as in B+-4). No variable is used before assignment. Print every assigned variable, alphabetically, with its final value.

## Answer

Parse each statement left to right: a VALUE is a variable if the next character is a capital letter, otherwise an optionally-signed integer; apply the optional operator and second value, and store the result. A final pass over A–Z prints the assigned variables.

Validation: the sample reproduces exactly, and 100 random generated programs agree with an independent evaluator. Nothing was submitted to the judge; solutions are written and tested locally only.
