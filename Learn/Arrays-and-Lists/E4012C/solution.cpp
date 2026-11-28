#include <iostream>
using namespace std;
int main() {
    int n;
    cin >> n;
    int values[100];
    for (int index = 0; index < n; index = index + 1) {
        values[index] = 0;
    }
    values[n - 1] = 1;
    for (int index = 0; index < n; index = index + 1) {
        if (index > 0) {
            cout << " ";
        }
        cout << values[index];
    }
    cout << "\n";
    return 0;
}
