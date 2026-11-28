#include <iostream>
using namespace std;
int main() {
    int battery, temperature, door_open, code_ok, fuel, reserve;
    cin >> battery >> temperature >> door_open >> code_ok >> fuel >> reserve;
    cout << "Launch checks\n";
    if (battery < 20 || temperature > 80) {
        cout << "Stopped: power\n";
        return 0;
    }
    cout << "Power check passed\n";
    if (door_open) {
        cout << "Stopped: access\n";
        return 0;
    }
    if (!code_ok) {
        cout << "Stopped: code\n";
        return 0;
    }
    if (fuel < reserve) {
        cout << "Stopped: fuel\n";
        return 0;
    }
    cout << "Launch ready\n";
    return 0;
}
