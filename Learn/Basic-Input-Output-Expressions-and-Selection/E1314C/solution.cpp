#include <iostream>
using namespace std;
int main() {
    int X;
    cin >> X;
    bool result = false;
    result = (X < 0 || X > 100);
    cout << result << "\n";
    return 0;
}
