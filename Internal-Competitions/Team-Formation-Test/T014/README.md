# T014 Decoder of convolutional codes

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T014). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A rate-1/2 convolutional encoder with two memory elements: for input bit M_j with state (M_{j−2}, M_{j−1}) (initially (0, 0)) it emits X'_j = M_{j−2} ⊕ M_{j−1} ⊕ M_j and X''_j = M_{j−2} ⊕ M_j, alternating. Given a received stream of N ≤ 20,000 bits, find an input stream whose encoding differs from it in the fewest bits; output that minimum distance D and one such input stream.

Sample: received 110111000110001111101100 → D = 2, input 110111001000.

## Answer

Viterbi decoding over the 4 encoder states: DP across the N/2 symbols with branch metrics equal to the Hamming distance between the emitted pair and the received pair, keeping predecessor state and bit per (step, state) for traceback. The final state is unconstrained (the encoder is not flushed).

Validation: the sample reproduces exactly (including the same optimal input stream), and 40 random short streams match brute force over all input streams, with the returned stream re-encoded to confirm it attains D. Nothing was submitted to the judge; solutions are written and tested locally only.
