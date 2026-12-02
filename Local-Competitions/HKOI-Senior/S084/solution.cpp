// S084 Defense Line
// With Dx = xB - xA, Dy = yB - yA, comparing squared Euclidean
// distances gives the linear form
//   F(x, y) = 2(Dx*x + Dy*y) - (xB^2 + yB^2 - xA^2 - yA^2):
// F < 0 -> A's city, F > 0 -> B's city, F = 0 -> boundary.
// Boundary cities and both defense lines lie in a bounded strip
// around the dividing line (O(N) cells). Per row, F is linear in x:
// the boundary point and the defense intervals come from integer
// division; row-edge cells (x = 1, x = N) are checked directly
// because one horizontal neighbour is missing there. A defense city
// of A is an F<0 city (not castle A) with a 4-neighbour having
// F >= 0, and symmetrically for B. Lists are sorted by (x, y),
// matching the samples.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
static ll ceilDiv(ll a, ll b) { // b > 0
	return a >= 0 ? (a + b - 1) / b : a / b; // C++ trunc toward 0 = ceil for a<0
}
static ll floorDiv(ll a, ll b) { // b > 0
	return a >= 0 ? a / b : -((-a + b - 1) / b);
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	ll N, xA, yA, xB, yB;
	if (!(cin >> N)) return 0;
	cin >> xA >> yA >> xB >> yB;
	ll Dx = xB - xA, Dy = yB - yA;
	ll K = xB * xB + yB * yB - xA * xA - yA * yA;
	auto F = [&](ll x, ll y) { return 2 * (Dx * x + Dy * y) - K; };
	vector<pair<ll, ll>> boundary, defA, defB;
	if (Dx == 0 && Dy == 0) {
		// Castles coincide: every city is equidistant (degenerate).
		for (ll x = 1; x <= N; x++)
			for (ll y = 1; y <= N; y++) boundary.push_back({x, y});
	} else if (Dx == 0) {
		// F depends only on y: whole rows share one class.
		for (ll y = 1; y <= N; y++) {
			ll f = F(1, y);
			if (f == 0) {
				for (ll x = 1; x <= N; x++) boundary.push_back({x, y});
			} else {
				bool nearA = false, nearB = false;
				if (y > 1) { ll g = F(1, y - 1); nearA |= g >= 0; nearB |= g <= 0; }
				if (y < N) { ll g = F(1, y + 1); nearA |= g >= 0; nearB |= g <= 0; }
				if (f < 0 && nearA)
					for (ll x = 1; x <= N; x++) if (!(x == xA && y == yA)) defA.push_back({x, y});
				if (f > 0 && nearB)
					for (ll x = 1; x <= N; x++) if (!(x == xB && y == yB)) defB.push_back({x, y});
			}
		}
	} else {
		ll alpha = 2 * Dx; // F(x, y) = alpha * x + c(y)
		// x-interval where loF <= alpha*x + c <= hiF, intersected with [X1, X2]
		auto interval = [&](ll c, ll loF, ll hiF, ll X1, ll X2, vector<pair<ll, ll>> &out, ll y, ll exX, ll exY) {
			ll lo, hi;
			if (alpha > 0) {
				lo = ceilDiv(loF - c, alpha);
				hi = floorDiv(hiF - c, alpha);
			} else {
				ll beta = -alpha;
				lo = ceilDiv(c - hiF, beta);
				hi = floorDiv(c - loF, beta);
			}
			lo = max(lo, X1); hi = min(hi, X2);
			for (ll x = lo; x <= hi; x++) {
				if (x == exX && y == exY) continue;
				out.push_back({x, y});
			}
		};
		for (ll y = 1; y <= N; y++) {
			ll c = 2 * Dy * y - K;
			if ((-c) % alpha == 0) {
				ll x = (-c) / alpha;
				if (1 <= x && x <= N) boundary.push_back({x, y});
			}
			// vertical increments available from this row: A-defense is
			// helped by the largest increment, B-defense by the smallest
			ll vertMax = LLONG_MIN / 4, vertMin = LLONG_MAX / 4;
			if (y > 1) { vertMax = max(vertMax, -2 * Dy); vertMin = min(vertMin, -2 * Dy); }
			if (y < N) { vertMax = max(vertMax, 2 * Dy); vertMin = min(vertMin, 2 * Dy); }
			ll deltaA = max(llabs(alpha), vertMax);
			ll deltaB = max(llabs(alpha), -vertMin);
			if (N >= 3) {
				interval(c, -deltaA, -1, 2, N - 1, defA, y, xA, yA);
				interval(c, 1, deltaB, 2, N - 1, defB, y, xB, yB);
			}
			// row-edge cells: check neighbours directly
			for (ll x : {1LL, N}) {
				if (N == 1 && x == N && y != 1) {} // N==1 handled by Dx==Dy==0 case
				ll fv = alpha * x + c;
				if (fv == 0) continue;
				bool nbGE = false, nbLE = false;
				const ll dxy[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
				for (auto &d : dxy) {
					ll nx = x + d[0], ny = y + d[1];
					if (nx < 1 || nx > N || ny < 1 || ny > N) continue;
					ll nf = F(nx, ny);
					if (nf >= 0) nbGE = true;
					if (nf <= 0) nbLE = true;
				}
				if (fv < 0 && nbGE && !(x == xA && y == yA)) defA.push_back({x, y});
				if (fv > 0 && nbLE && !(x == xB && y == yB)) defB.push_back({x, y});
				if (N == 1) break;
			}
		}
	}
	sort(boundary.begin(), boundary.end());
	sort(defA.begin(), defA.end());
	sort(defB.begin(), defB.end());
	string out;
	auto emit = [&](const vector<pair<ll, ll>> &v) {
		out += to_string(v.size()) + "\n";
		for (auto &p : v) out += to_string(p.first) + " " + to_string(p.second) + "\n";
	};
	emit(boundary);
	emit(defA);
	emit(defB);
	cout << out;
	return 0;
}
