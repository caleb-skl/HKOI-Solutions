#include <iostream>
#include <string>
using namespace std;
int main() {
    int number;
    string line;
    cin >> number;
    getline(cin, line);  // consume the leftover newline
    getline(cin, line);
    cout << line << "\n";
    return 0;
}
