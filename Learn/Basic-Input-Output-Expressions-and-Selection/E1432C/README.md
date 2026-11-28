# E1432C — Stop at the First Failed Check (C++)

Source: https://judge.hkoi.org/task/E1432C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied C++ program to check whether a launch can proceed. It reads the battery level, temperature, door state, access-code result, fuel amount and reserve fuel amount. The first check is already written (battery < 20 or temperature > 80 → Stopped: power). Complete the missing code using return statements so the program stops at the first failed check: if the door is open, print Stopped: access and return 0; otherwise, if the access code is not accepted, print Stopped: code and return 0; otherwise, if the fuel amount is below the reserve fuel amount, print Stopped: fuel and return 0. If all checks pass, the program prints Launch ready.

## Input

Read six integers on one line: battery, temperature, door_open, code_ok, fuel, and reserve. Each value is between 0 and 100. door_open is 1 if the door is open, code_ok is 1 if the access code is accepted.

## Output

Print the check results as shown in the examples.

## Constraints

- 0 ≤ each value ≤ 100

## Samples

### Sample 1

Input:
```
10 25 0 0 80 10
```

Output:
```
Launch checks
Stopped: power
```

### Sample 2

Input:
```
50 25 1 0 80 10
```

Output:
```
Launch checks
Power check passed
Stopped: access
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
