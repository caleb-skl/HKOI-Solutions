// J033 Goldbach's Conjecture: find primes p1 <= p2 with
// p1 + p2 = n minimising p2 - p1, i.e. the pair closest to
// n/2. Sieve up to n (<= 10^7), then walk p1 down from n/2
// until both p1 and n - p1 are prime. (For odd n the only
// possible pair is 2 + (n-2), which the same walk finds when
// it exists.)
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	vector<bool> isPrime(n + 1, true);
	isPrime[0] = isPrime[1] = false;
	for (int i = 2; 1LL * i * i <= n; i++)
		if (isPrime[i])
			for (int j = i * i; j <= n; j += i) isPrime[j] = false;
	for (int p1 = n / 2; p1 >= 2; p1--) {
		if (isPrime[p1] && isPrime[n - p1]) {
			cout << p1 << ' ' << n - p1 << "\n";
			return 0;
		}
	}
	return 0;
}
