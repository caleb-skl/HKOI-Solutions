# 20186 — Trip Routing

Source: https://judge.hkoi.org/task/20186 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Your employer, the California Car Club (CCC), has decided to provide a trip routing service to its members. You have been hired to write a program to provide this service. The map data is a list of highway segments, each of which connects two cities. Each segment has a length in miles. The program should find the shortest route between any two cities, using the highway segments. If there are multiple shortest routes, the program should choose the one with the fewest number of segments. If there are still multiple shortest routes with the same number of segments, the program should choose the one that is lexicographically smallest, where the route is represented as a sequence of city names, in order from the departure point to the destination point. Note that the lexicographic order is based on the ASCII values of the characters in the city names, and that the comparison is case-sensitive.

## Input

Input to your program will be in two parts. The first part is a map in the form of a list of highway segments. Each segment is designated by a line containing four fields which are separated by commas. The first two fields are 1–20 characters each, and are the names of the cities which are at each end of the highway segment. The third field is the 1–10 character name of the route. The fourth field is the number of miles between the two end points, expressed as a positive integer. The highway segment list will be terminated by an empty line. The second part of the input is a list of departure point–destination point pairs, one per line. The departure point is given first, followed by a comma and the destination point. Each of the cities is guaranteed to have appeared in the first part of the input data, and there will be a path that connects them. The list is terminated by the end of file.

## Output

The output should be a series of reports, one for each departure point–destination point pair in the input. Each report should be in exactly the same form as those in the example below. There should be two blank lines before each report.

## Samples

Sample 1 input:
```
San Luis Obispo,Bakersfield,CA-58,117
Bakersfield,Mojave,CA-58,65
Mojave,Barstow,CA-58,70
Barstow,Baker,I-15,62
Baker,Las Vegas,I-15,92
San Luis Obispo,Santa Barbara,US-101,106
San Luis Obispo,Santa Barbara,CA-1,113
Santa Barbara,Los Angeles,US-101,95
Bakersfield,Wheeler Ridge,CA-99,24
Wheeler Ridge,Los Angeles,I-5,88
Mojave,Los Angeles,CA-14,94
Los Angeles,San Bernardino,I-10,65
San Bernardino,Barstow,I-15,73
Los Angeles,San Diego,I-5,121
San Bernardino,San Diego,I-15,103

Santa Barbara,Las Vegas
San Diego,Los Angeles
San Luis Obispo,Los Angeles
```
Sample 1 output (two blank lines precede each report):
```
From                To                Route     Miles
-------------------- -------------------- ---------- -----
Santa Barbara       Los Angeles         US-101       95
Los Angeles         San Bernardino      I-10         65
San Bernardino      Barstow             I-15         73
Barstow             Baker               I-15         62
Baker               Las Vegas           I-15         92
                                                  -----
                                    Total           387


From                To                Route     Miles
-------------------- -------------------- ---------- -----
San Diego           Los Angeles           I-5        121
                                                  -----
                                    Total           121


From                To                Route     Miles
-------------------- -------------------- ---------- -----
San Luis Obispo     Santa Barbara       US-101       106
Santa Barbara       Los Angeles         US-101        95
                                                  -----
                                    Total           201
```

## Constraints

There will be no more than 100 cities in the map and no more than 200 highway segments. The total distance in each best route is guaranteed to fit within a 16-bit integer.

## Notes

The archived program runs Dijkstra with the composite key (total miles, number of segments, city-name sequence, route-name sequence), which implements the page's three tie-breaking rules in order; segments are traversable in both directions. The report layout uses the column widths anchored by the sample's separator line — From 20, To 20, Route 10, Miles 5, separated by single spaces, with Miles (and the Total) right-justified and a dashed rule under the Miles column above the Total row; the exact spacing of the sample's text rows could not be recovered character-for-character from the judge page, so minor spacing differences from the printed sample are possible. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
