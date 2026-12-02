// PL16Y Pizza Slice
// Area of one slice = pi * (D/2)^2 / N.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	double D, N;
	if (!(cin >> D >> N)) return 0;
	const double PI = acos(-1.0);
	double ans = PI * (D / 2) * (D / 2) / N;
	cout.setf(ios::fixed);
	cout << setprecision(10) << ans << "\n";
	return 0;
}
