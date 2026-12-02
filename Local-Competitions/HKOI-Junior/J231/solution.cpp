// J231 Bubble Tea Shop: total = base price of the tea + ice surcharge
// + sugar surcharge + prices of the DISTINCT toppings.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int B;
	if (!(cin >> B)) return 0;
	string dummy;
	getline(cin, dummy);
	string I, S;
	getline(cin, I);
	getline(cin, S);
	int N;
	cin >> N;
	getline(cin, dummy);
	static const int tea[11] = {0, 15, 15, 15, 18, 18, 18, 20, 20, 30, 30};
	int total = tea[B];
	if (I == "Less Ice") total += 2;
	else if (I == "No Ice") total += 3;
	if (S == "50%") total += 1;
	else if (S == "30%") total += 2;
	else if (S == "0%") total += 4;
	if (N > 0) {
		string line;
		getline(cin, line);
		static const unordered_map<string, int> price = {
			{"Pearl", 4}, {"Pudding", 4}, {"Aloe", 5}, {"Agar", 5},
			{"Grass Jelly", 6}, {"Lychee Jelly", 6}, {"Coffee Jelly", 6},
			{"Red Beans", 7}, {"Crystal Jelly Ball", 7}};
		set<string> seen;
		size_t pos = 0;
		while (true) {
			size_t comma = line.find(", ", pos);
			string item = line.substr(pos, comma == string::npos ? string::npos : comma - pos);
			if (seen.insert(item).second) total += price.at(item);
			if (comma == string::npos) break;
			pos = comma + 2;
		}
	}
	cout << total << "\n";
	return 0;
}
