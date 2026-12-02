// J021 Date Sorting: parse lines of the form
// "D, MonthName YYYY", sort chronologically (stable, so equal
// dates keep input order), and print the original lines.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	string line;
	getline(cin, line);
	static const char* names[12] = {"January", "February", "March", "April",
									"May", "June", "July", "August",
									"September", "October", "November", "December"};
	struct Item { int y, m, d; string text; };
	vector<Item> items;
	for (int i = 0; i < n; i++) {
		getline(cin, line);
		if (line.empty()) { i--; continue; }
		int comma = (int)line.find(',');
		int d = stoi(line.substr(0, comma));
		string rest = line.substr(comma + 2); // "Month YYYY"
		int sp = (int)rest.rfind(' ');
		string mon = rest.substr(0, sp);
		int y = stoi(rest.substr(sp + 1));
		int m = 0;
		for (int k = 0; k < 12; k++) if (mon == names[k]) m = k + 1;
		items.push_back({y, m, d, line});
	}
	stable_sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
		return tie(a.y, a.m, a.d) < tie(b.y, b.m, b.d);
	});
	for (auto& it : items) cout << it.text << "\n";
	return 0;
}
