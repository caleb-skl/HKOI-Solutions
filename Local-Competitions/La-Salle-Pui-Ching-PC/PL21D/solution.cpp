// PL21D - Double Queue
// Dan visits both shops in some order. For one shop,
// given Dan's arrival time t, the customers ahead of
// him are the initial queue plus everyone arriving at
// time <= t (ties go to the other customers); simulate
// the server through exactly those customers (with idle
// gaps), then Dan is served. Try both orders and take
// the minimum total finish time.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// time Dan finishes at a shop with initial queue Q,
// service time S, arrivals arr (sorted), arrival time t
ll finishAt(ll Q, ll S, const vector<ll>& arr, ll t) {
	ll f = 0; // time the server becomes free
	f = Q * S; // initial customers are all present at 0
	for (ll at : arr) {
		if (at > t) break;
		f = max(f, at) + S;
	}
	return max(f, t) + S;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	ll Qa, Qb, Sa, Sb, W;
	if (!(cin >> Qa >> Qb >> Sa >> Sb >> W)) return 0;
	int N, M;
	cin >> N >> M;
	vector<ll> A(N), B(M);
	for (int i = 0; i < N; i++) cin >> A[i];
	for (int i = 0; i < M; i++) cin >> B[i];
	ll fa = finishAt(Qa, Sa, A, 0);
	ll totalA = finishAt(Qb, Sb, B, fa + W);
	ll fb = finishAt(Qb, Sb, B, 0);
	ll totalB = finishAt(Qa, Sa, A, fb + W);
	cout << min(totalA, totalB) << "\n";
	return 0;
}
