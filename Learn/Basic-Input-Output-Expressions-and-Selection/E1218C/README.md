# E1218C — Named Constant (C++)

Source: https://judge.hkoi.org/task/E1218C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A worker is paid at a rate of 80 dollars per hour. Read two integers `h1` and `h2`, the number of hours worked on the first and second days, and calculate the total pay for both days. Use the named constant `RATE` to represent the hourly pay rate (80). Complete the supplied program by editing only the region between `// TODO BEGIN` and `// TODO END`:

```cpp
#include <iostream>
using namespace std;
int main() {
    int h1, h2;
    cin >> h1 >> h2;
    int total;
    // TODO BEGIN
    // Write your code here.
    // TODO END
    cout << total << "\n";
    return 0;
}
```

## Input

The input consists of two lines. The first line contains an integer `h1`, and the second line contains an integer `h2`.

## Output

Output a single line containing the total pay `RATE * (h1 + h2)`.

## Constraints

- 0 ≤ h1 ≤ 24
- 0 ≤ h2 ≤ 24

## Samples

### Sample 1

Input:
```
3
5
```

Output:
```
640
```

### Sample 2

Input:
```
4
0
```

Output:
```
320
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
