// J024 Statistical Analysis: print the mean (rounded to 3
// decimal places), the median (as an integer if whole, else
// with 1 decimal place), and the mode (guaranteed unique).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	vector<int> a(n);
	long long sum = 0;
	for (int i = 0; i < n; i++) {
		cin >> a[i];
		sum += a[i];
	}
	double mean = (double)sum / n;
	cout.setf(ios::fixed);
	cout << setprecision(3) << mean << "\n";
	sort(a.begin(), a.end());
	if (n % 2 == 1) {
		cout << a[n / 2] << "\n";
	} else {
		int s = a[n / 2 - 1] + a[n / 2];
		if (s % 2 == 0) cout << s / 2 << "\n";
		else cout << s / 2 << ".5\n";
	}
	vector<int> freq(30001, 0);
	int mode = a[0], best = 0;
	for (int v : a) {
		if (++freq[v] > best) {
			best = freq[v];
			mode = v;
		}
	}
	cout << mode << "\n";
	return 0;
}
