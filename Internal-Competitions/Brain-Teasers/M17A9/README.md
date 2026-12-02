# M17A9 Go to School by Bus

Source: Internal Competitions / Brain Teasers — M17A9 Go to School by Bus (2017 April Fool's Contest, author microtony). 15 s / 256 MB.

## Problem — as printed

The statement is an image of a CUHK Route N bus timetable (a campus loop from University MTR Station, buses every 15 minutes in the evening), followed by: Input — "The input is a question from your friend." Output — "Output a single sentence in one line to answer your friend."

## Answer

Both printed samples are answered identically, whatever the question:

- "How do you go to school?" → "I go to school by bus."
- "Why are you here at the MTR station?" → "I go to school by bus."

The timetable is a red herring; the filed program ignores its input and prints the one sentence.

File: `solution.cpp` (C++17).
