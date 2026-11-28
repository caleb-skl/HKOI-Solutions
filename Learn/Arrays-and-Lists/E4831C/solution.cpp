#include <iostream>
using namespace std;
int main() {
    int values[100];
    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> values[i];
    }
    int X;
    cin >> X;
    if (N < 100) {
        values[N] = X;
        N = N + 1;
        for (int i = 0; i < N; i++) {
            cout << values[i];
            if (i + 1 < N) {
                cout << " ";
            }
        }
        cout << "\n";
    } else {
        cout << "Full\n";
    }
    return 0;
}
