#include <iostream>
#include <string>
using namespace std;
int main() {
    string s;
    char target, replacement;
    if (cin >> s >> target >> replacement) {
        for (char& c : s) {
            if (c == target) {
                c = replacement;
            }
        }
        cout << s << "\n";
    }
    return 0;
}
