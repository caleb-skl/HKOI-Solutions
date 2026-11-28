# D502 — Weather statistics

Source: https://judge.hkoi.org/task/D502 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The Hong Kong Observatory has many weather stations across Hong Kong, each reporting a temperature reading. Read the weather information from a text file — each line names a station's location followed by its temperature (an integer) and the word "degrees" — and compute and display the minimum and maximum temperatures in Hong Kong. SPECIAL I/O: the input is stored in the file weather.txt; output goes to standard output. (The archived program reads weather.txt when the file is present and falls back to standard input otherwise, which makes no difference on the judge.)

## Input

File weather.txt: between 20 and 25 lines, each describing one weather station: its location and the temperature reading (an integer), in the format shown in the sample. No station is out of service and no temperature is below zero.

## Output

Output two integers in one line: the minimum and the maximum temperatures, separated by a space.

## Constraints

- The file has between 20 and 25 lines
- Temperatures are integers, not below zero

## Samples

### Sample 1

Input:
```
King's Park              9 degrees;
Wong Chuk Hang           8 degrees;
Ta Kwu Ling              4 degrees;
Lau Fau Shan             7 degrees;
Tai Po                   6 degrees;
Sha Tin                  6 degrees;
Tuen Mun                 8 degrees;
Tseung Kwan O            6 degrees;
Sai Kung                 8 degrees;
Cheung Chau              8 degrees;
Chek Lap Kok            10 degrees;
Tsing Yi                 9 degrees;
Shek Kong                5 degrees;
Tsuen Wan Ho Koon        6 degrees;
Tsuen Wan Shing Mun Valley  7 degrees;
Hong Kong Park           9 degrees;
Shau Kei Wan             9 degrees;
Kowloon City             9 degrees;
Happy Valley             9 degrees;
Wong Tai Sin             9 degrees;
Stanley                  9 degrees;
Kwun Tong                8 degrees;
Sham Shui Po             8 degrees;
Kai Tak Runway Park     10 degrees;
Yuen Long Park           6 degrees.
```

Output:
```
4 10
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
