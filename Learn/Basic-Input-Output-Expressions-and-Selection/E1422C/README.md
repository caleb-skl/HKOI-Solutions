# E1422C — Nested Admission Check (C++)

Source: https://judge.hkoi.org/task/E1422C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied C++ program to check whether a visitor can be admitted. The program reads an integer age and an integer has_id (1 if the visitor has identification, 0 otherwise) on one line. If the visitor is under 18, the program outputs Too young. Otherwise: Yes if age ≥ 18 and has_id is 1; No if age ≥ 18 and has_id is 0.

```cpp
#include <iostream>
using namespace std;
int main() {
    int age, has_id;
    cin >> age >> has_id;
    if (age < 18) {
        cout << "Too young\n";
    } else {
        // TODO BEGIN
        // Write your code here.
        // TODO END
    }
    return 0;
}
```

## Input

Read one integer age and one integer has_id (0 or 1) on one line.

## Output

Output exactly one of Yes, No, or Too young on one line.

## Constraints

- 0 ≤ age ≤ 120
- has_id is 0 or 1

## Samples

### Sample 1

Input:
```
18 1
```

Output:
```
Yes
```

### Sample 2

Input:
```
20 0
```

Output:
```
No
```

### Sample 3

Input:
```
16 1
```

Output:
```
Too young (rule; judge output cell shows No — see note)
```

> **Note:** On the judge page, Sample 3's output cell shows "No" for input 16 1, but the stated rule and the sample's own explanation both say the output is "Too young". The archived answer follows the rule.

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
