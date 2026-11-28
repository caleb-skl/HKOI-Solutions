#include <iostream>
using namespace std;
int main() {
    const int RATE = 80;
    int h1, h2;
    cin >> h1 >> h2;
    int total;
    total = RATE * (h1 + h2);
    cout << total << "\n";
    return 0;
}
