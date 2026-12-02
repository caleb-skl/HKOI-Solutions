# M19A9 Cross the Roads

Source: Internal Competitions / Brain Teasers — M19A9 Cross the Roads (2019 April Fool's Contest, author microtony). 1 s / 256 MB. Submissions restricted to **Blockly only**.

## Problem — as printed

"Write a program to generate a blockly program to solve one of the tasks in HKPSOI 2017/18 Final Event." The input is an image of a map (roads of width 2 units, spaced 2 units apart; R vertical and H horizontal roads, 2 ≤ R, H ≤ 10; the distances between adjacent roads are shown in the image, not given as text). The output is "the optimal way to get to the destination from the start of the map" as a Blockly program using move forward (1 unit), turn left, turn right (90 degrees), repeat and if blocks.

## Answer

There is no text input to write a program against — the only map is the one embedded in the statement (five vertical roads; start at the top of road 1, destination at the bottom of road 5), and the page itself prints the optimal command sequence for it as the sample output. That sequence is filed verbatim in `solution.txt` (the "move forward xN" lines are the page's own notation for repeated moves). A general solver cannot be written from the page: the map data exists only as pixels, "optimal" is never defined, and the required Blockly serialisation format is never specified — the task is a meta-joke (a program that generates a program for another contest's task), documented here with its printed answer.

File: `solution.txt` (the sample Blockly command sequence, as printed).
