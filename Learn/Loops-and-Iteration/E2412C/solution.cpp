#include <iostream>
using namespace std;
int main() {
    int a, b, k;
    cin >> a >> b >> k;
    int value = a;
    while (value < b) {
        value = value + k;
    }
    cout << value << "\n";
    return 0;
}
