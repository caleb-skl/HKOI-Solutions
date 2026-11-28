#include <iostream>
using namespace std;
int main() {
    int n;
    cin >> n;
    int value = n;
    while (value >= 1) {
        cout << value << "\n";
        value = value - 1;
    }
    return 0;
}
