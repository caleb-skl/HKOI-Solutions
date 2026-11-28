#include <iostream>
using namespace std;
int main() {
    int x;
    cin >> x;
    while (x >= 0) {
        int v;
        cin >> v;
        x -= v;
    }
    cout << x << "\n";
    return 0;
}
