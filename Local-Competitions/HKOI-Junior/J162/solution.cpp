// J162 Time Zones: convert hh mm from zone A to zone B using the
// printed UTC offsets (minutes): PST -480, MST -420, EST -300,
// GMT 0, MSK 180, IST 330, NPT 345, HKT 480, JST 540, ACDT 630.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	map<string, int> off = {
		{"PST", -480}, {"MST", -420}, {"EST", -300}, {"GMT", 0},
		{"MSK", 180}, {"IST", 330}, {"NPT", 345}, {"HKT", 480},
		{"JST", 540}, {"ACDT", 630}};
	int hh, mm;
	if (!(cin >> hh >> mm)) return 0;
	string za, zb;
	cin >> za >> zb;
	int t = hh * 60 + mm - off[za] + off[zb];
	t = ((t % 1440) + 1440) % 1440;
	cout << setw(2) << setfill('0') << t / 60 << ' '
	     << setw(2) << setfill('0') << t % 60 << "\n";
	return 0;
}
