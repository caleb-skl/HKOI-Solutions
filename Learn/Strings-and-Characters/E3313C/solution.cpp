#include <iostream>
#include <string>
using namespace std;
int main() {
    string digits;
    cin >> digits;
    int total = 0;
    total = (digits[0] - '0') + (digits[1] - '0');
    cout << total << "\n";
    return 0;
}
