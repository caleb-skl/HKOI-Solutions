#include <iostream>
#include <string>
using namespace std;
int main() {
    string secret;
    char guess;
    cin >> secret >> guess;
    string reveal(secret.length(), '_');
    for (size_t i = 0; i < secret.length(); i++) {
        if (secret[i] == guess) reveal[i] = guess;
    }
    cout << reveal << '\n';
    return 0;
}
