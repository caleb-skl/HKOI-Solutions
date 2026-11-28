#include <iostream>
using namespace std;
int main() {
    int n;
    cin >> n;
    int values[100];
    for (int index = 0; index < n; index = index + 1) {
        cin >> values[index];
    }
    for (int index = 0; index < n; index = index + 1) {
        cout << index << " " << values[index] << "\n";
    }
    return 0;
}
