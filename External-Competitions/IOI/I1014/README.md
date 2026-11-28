# I1014 - Languages

Source: HKOI Judge — IOI 2008 "Languages" (External Competitions / IOI). Time limit 2.000 s; memory limit 1 GB.

## Problem

There are 56 languages. Given one training excerpt per language (the page prints all 56 — the first 100 symbols of an excerpt in each language, in language order), identify the language of each excerpt in a test set.

Scoring as printed: with alpha the average accuracy over all test cases, subtask 1 (30 points) is scored in full if alpha >= 0.3, and subtask 2 (80 points) scores 114 * (alpha - 0.3). (The two subtasks sum to 110 points, and a quantity beta — accuracy on test cases where the program requests at most 2 excerpts — is defined but never used in the printed rules.)

## Note on the statement

The page contradicts itself about the interface. Its INPUT section describes a batch format: the first line is the number of test cases T (1 <= T <= 100); each test case starts with the number of excerpts N (1 <= N <= 56); each excerpt is given as a length L (1 <= L <= 100) followed by L lines of a single character; the answer for a case is N lines with the language number (1..56) of each excerpt. Its INTERACTION section instead describes an interactive protocol in which the judge sends N, the program replies with a number M of excerpts it wants to see, the judge sends M excerpts, and the program answers using printf/scanf with flushing. The two cannot both be followed. The archived program follows the INPUT/OUTPUT sections.

## Answer

See `solution.py`. It embeds the page's 56 training excerpts as its training set and classifies each test excerpt by character-trigram cosine similarity against them, reading test cases in the batch format described above. On a self-test feeding the 56 training excerpts back as a test case, it classifies all 56 as their own language.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2008 organizer. Task used under fair use as a license was not specified.
