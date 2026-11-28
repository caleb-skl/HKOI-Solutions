# I1123 - Parrots

Source: HKOI Judge — IOI 2011 "Parrots" (External Competitions / IOI). Time limit 2.000 s; memory limit 1 GB.

## Problem

A sender holds a message of N numbers, each between 0 and 255 (1 <= N <= 32). The sender encodes it as a sequence of at most 64 numbers between 0 and 255 (the parrots' words). The receiver gets those numbers in a random (shuffled) order — so only the multiset of values carries information — and must recover the original message exactly.

On this judge the task is a standard input/output program run twice. The first input number is the mode: 0 for encoder, 1 for decoder.

- Encoder mode: the input is N followed by the N message numbers. Output the number of parrots R followed by the R encoded numbers.
- Decoder mode: the input is R followed by the R shuffled numbers. Output the original message: N followed by the N numbers (as the statement specifies; the page's printed sample output for decoder mode appears to show only the message numbers themselves).

Subtask 5 is scored by the maximum number of parrots R used: 45 * (32 - R) / (32 - 12) points, with 0 if R > 32 or R < 12.

## Samples

Encoder mode — input `0 / 3 / 10 30 20`, one valid output printed on the page is `7 7 3 2 70 15 20 3` (7 parrots saying 7, 3, 2, 70, 15, 20, 3). Decoder mode — input `1 / 7 / 3 20 70 15 2 3 7` (a shuffle of those words), output the message `10 30 20`. Any encoder/decoder pair that round-trips is accepted; the archived pair's encoding differs from the printed illustration.

## A note on the parrot cap

No encoding can meet the page's limits for arbitrary long messages: there are only C(319, 64) ≈ 2^226.5 multisets of 64 values between 0 and 255, fewer than the 2^256 possible messages of length 32, and C(287, 32) ≈ 2^141 rules out subtask 5's full-marks target of R <= 12 as well. So the large-N test data, if any, cannot be worst-case arbitrary. The archived scheme is information-theoretically optimal for this channel: it uses the smallest possible number of parrots for every message — within the 64 cap up to N = 27 (R = 63), and R = 81 at N = 32.

## Answer

See `solution.py`. The message is packed into one integer J = M * 64 + N (M = the message as a big-endian number), and J is written as a combination in the combinatorial number system: with R minimal such that C(R + 255, R) > J, the parrot multiset is the combination of rank J. Decoding ranks the received multiset and unpacks N and M. Verified on hundreds of random messages of every length, including all-zero and all-255 messages.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2011 organizer. Task used under fair use as a license was not specified.
