# M19A0 Recursion

Source: Internal Competitions / Brain Teasers — M19A0 Recursion (2019 April Fool's Contest, author percywtc). Output-only.

## Problem

The entire statement is one QR code. Output: "a string with 16 characters."

## Answer — the chain, followed and decoded in full

Each QR code encodes the URL of the next image under `https://judge.hkoi.org/task/M19A0/image/`:

1. (statement QR) → `hint0.png`
2. `hint0.png` → `hint1.png`
3. `hint1.png` → `hint2.png`
4. `hint2.png` → `hint3.png`
5. `hint3.png` → `sorrythenextoneisnothint4.png` (hint4.png itself 404s)
6. `sorrythenextoneisnothint4.png` → `hint32767.png`
7. `hint32767.png` → `doyouloverecursion.png`
8. `doyouloverecursion.png` → `recursionissofun.png`
9. `recursionissofun.png` → `nevergiveup.png`
10. `nevergiveup.png` → `youaresoclose.png`
11. `youaresoclose.png` → `jp0NqQYXKRtMs9Cf.png`

The last image (591 × 591) is not a QR code but an anamorphic illusion: squashing it vertically reveals the text "OUTPUT THE FILENAME", and squashing it horizontally reveals "OF THIS IMAGE". The filename of that image, without the extension, is exactly 16 characters — the answer:

**jp0NqQYXKRtMs9Cf** (filed in `solution.txt`).

Every QR payload above was decoded locally with a real QR decoder from the downloaded images, and the final image's hidden text was read from aspect-ratio-squashed renders, so the chain is verified end to end rather than transcribed from the page.

File: `solution.txt` (the output-only answer).
