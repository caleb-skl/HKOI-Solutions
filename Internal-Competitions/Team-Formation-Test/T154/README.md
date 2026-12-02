# T154 Barcode Scanner

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T154). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The input is a 300×400 8-bit greyscale image (300 lines of 400 integers) containing an EAN-13 barcode. Print digits 2–13 of the code (the first digit is not printed in the barcode's bars in directly readable form — it is encoded in the left digits' parity pattern). Scoring is by the length of the longest common subsequence between the output and the true 12 digits (12 → 100%, 11 → 80%, …, ≤ 3 → 0%), with two tests per subtask and the subtask score taken as the lower of the two. The nine subtasks escalate from identical geometry with only the value changed (1), through fixed noise/occlusion filters (2–3), similar geometric transformations (4–5) and transformations plus modifications (6), to real photographs (7) and arbitrary decodable images (8–9). The companion task T155 publishes the sample images for this decoder (18 samples, two per subtask).

## Answer

A self-contained C++ decoder (no external libraries) built from three checksum-validated stages combined by voting — since every accepted decode must satisfy the EAN-13 checksum and parity pattern, false positives are essentially impossible:

1. Scanline decoding of individual rows on three image variants — the raw image, a column-averaged copy (bars are vertical, so averaging along columns preserves them while destroying speckle noise), and a Gaussian-smoothed copy. Each row is binarised at its own percentile threshold; runs of dark/light pixels are scanned for a guard pattern (three consecutive runs of similar width starting with a bar), from which the module width is estimated and the 95 modules are sampled (with small width corrections, in both directions).
2. A span decoder: the barcode's column extent is found from the column dark-profile (Otsu threshold), and rows are sampled across that span with small expansion variations.
3. An angle fan: if no row decodes, scanlines are swept through the image at angles from −45° to +45° on the raw and smoothed images and decoded the same way.

If nothing validates, a fallback prints a per-module majority consensus decoded chunk-wise by nearest code, which still earns partial LCS credit.

Validation against the 18 published T155 samples: the decoder reproduces the exact 12 digits for both samples of subtasks 1, 2, 3, 4 and 6 (10 of 18 images). The subtask-5 pair (strong perspective distortion) and the subtask 7–9 photographs (curved/rotated real-world images) do not decode — only the fallback output is produced there. That limitation is documented rather than hidden: the scanline model assumes a locally uniform module width, which those images violate. Nothing was submitted to the judge; solutions are written and tested locally only.
