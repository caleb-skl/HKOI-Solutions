# N1623 - 曠野大計算 (The Great Wilderness Calculation)

Source: HKOI Judge — NOI 2016 (External Competitions / NOI). Time limit 2.000 s; memory limit 512 MB. The N1623 page carries no statement of its own; it states the task is identical to M23A1, whose page this summary follows.

## Problem

Design a program for a computer built of numbered computation nodes. Node types: `I` (take the next input), `O i` (output node i), `+ i j`, `* i j`, `- i` (negation), `> i j` (compare), `M i j` (maximum), `< i k` and `> i k` (shifts by a constant k), `E i` (exp), `L i` (log). Operands refer to earlier nodes or are constants; arithmetic is decimal with 90 fractional digits. The input is a single integer: which of ten subtasks to solve — (1) output −2a−2b; (2) output 1/(1+e^{17a}); (3) output the sign of a; (4) output |a|; (5) read 32 bits and output their binary value; (6) read a < 2^32 and output its 32 bits, high to low; (7) output a xor b; (8) output a/10; (9) sort 16 numbers; (10) output (a·b) mod m. Fewer nodes score more (per-subtask thresholds on the page); using Compare, Max or Multiply at all costs 4 marks each. At most 10,000 nodes.

## Sample

Input `1` → the 10-node program `I`, `+ 1 1`, `- 2`, `I`, `+ 4 4`, `- 5`, `+ 3 6`, `- 7`, `- 8`, `O 9`.

## Answer

See `solution.py`: it prints a node program for the requested subtask. Subtask 1 reproduces the page's sample program exactly. The others are constructions under the documented semantics (compare yields 1 if the first operand is greater, else 0; E and L are exp and ln; constants allowed as operands): the sigmoid as exp(−ln(1 + exp(17a))); sign from two compares; absolute value as max(a, −a); bit extraction greedily from the top (bit_k = [remainder > 2^k − 1]) for subtasks 6, 7 and 10; Horner doubling for 5 and for the xor recombination in 7; a Batcher sorting network with max / sum-minus-max comparators for 9; and exact modular multiplication by binary expansion with conditional subtraction for 10. Shift nodes are avoided entirely (the page's right-shift symbol collides with compare). Node counts: 10, 8, 6, 4, 95, 161, 481, 3, 284, 989. Every construction was verified by simulating the documented semantics on random inputs (subtask 2 within 10^−9; the integer subtasks exactly).

---
Statement summary based on the HKOI Judge task page (via M23A1). Copyright China Computer Federation.
