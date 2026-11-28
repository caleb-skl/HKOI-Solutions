#include <iostream>
using namespace std;
int main() {
    int n;
    cin >> n;
    int values[100];
    for (int index = 0; index < n; index = index + 1) {
        cin >> values[index];
    }
    int extra;
    cin >> extra;
    values[n] = extra;
    n = n + 1;
    for (int index = 0; index < n; index = index + 1) {
        if (index > 0) {
            cout << " ";
        }
        cout << values[index];
    }
    cout << "\n";
    return 0;
}
