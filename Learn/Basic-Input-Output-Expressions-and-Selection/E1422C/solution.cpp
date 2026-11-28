#include <iostream>
using namespace std;
int main() {
    int age, has_id;
    cin >> age >> has_id;
    if (age < 18) {
        cout << "Too young\n";
    } else {
        if (has_id == 1) cout << "Yes\n";
        else cout << "No\n";
    }
    return 0;
}
