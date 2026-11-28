#include <iostream>
#include <vector>
using namespace std;
int main() {
    int N;
    cin >> N;
    int P;
    cin >> P;
    vector<bool> prime(N + 1, true);
    prime[0] = false;
    prime[1] = false;
    for (int m = 2 * P; m <= N; m += P) {
        prime[m] = false;
    }
    for (int i = 0; i <= N; i++) {
        cout << (prime[i] ? 1 : 0);
    }
    cout << "\n";
    return 0;
}
