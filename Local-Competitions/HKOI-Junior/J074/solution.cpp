// J074 Best Plan: for each query t, output min_i (A_i + B_i t)
// rounded to 3 decimal places. All inputs have exactly 3
// decimal places, so with a = 1000*A, b = 1000*B, s = 1000*t
// the exact fee in millionths is a*1000 + b*s, an integer.
// Lines are inserted into a Li Chao tree over s in
// [0, 6,000,000]; answers are rounded half up to thousandths.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF = (i64)4e18;

struct Line {
	i64 m, c; // y = m * x + c (millionths)
	i64 get(i64 x) const { return m * x + c; }
};

struct LiChao {
	int n;
	vector<Line> t;
	LiChao(int n = 0) { init(n); }
	void init(int n_) {
		n = n_;
		t.assign(4 * max(1, n), {0, INF});
	}
	void add(Line nw) { add(1, 0, n - 1, nw); }
	void add(int v, int l, int r, Line nw) {
		int mid = (l + r) / 2;
		bool atL = nw.get(l) < t[v].get(l);
		bool atM = nw.get(mid) < t[v].get(mid);
		if (atM) swap(t[v], nw);
		if (l == r) return;
		if (atL != atM) add(v * 2, l, mid, nw);
		else add(v * 2 + 1, mid + 1, r, nw);
	}
	i64 query(i64 x) const { return query(1, 0, n - 1, (int)x); }
	i64 query(int v, int l, int r, int x) const {
		i64 res = t[v].get(x);
		if (l == r) return res;
		int mid = (l + r) / 2;
		if (x <= mid) return min(res, query(v * 2, l, mid, x));
		return min(res, query(v * 2 + 1, mid + 1, r, x));
	}
};

static i64 parseMilli(const string& s) {
	// "123.456" -> 123456 (inputs carry exactly 3 decimals, but
	// tolerate fewer)
	bool neg = false;
	size_t i = 0;
	if (i < s.size() && s[i] == '-') { neg = true; i++; }
	i64 whole = 0;
	while (i < s.size() && isdigit((unsigned char)s[i])) whole = whole * 10 + (s[i++] - '0');
	i64 frac = 0;
	int digits = 0;
	if (i < s.size() && s[i] == '.') {
		i++;
		while (i < s.size() && isdigit((unsigned char)s[i])) {
			if (digits < 3) { frac = frac * 10 + (s[i] - '0'); digits++; }
			i++;
		}
	}
	while (digits < 3) { frac *= 10; digits++; }
	i64 v = whole * 1000 + frac;
	return neg ? -v : v;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	const int SMAX = 6000000;
	LiChao lc(SMAX + 1);
	for (int i = 0; i < N; i++) {
		string sa, sb;
		cin >> sa >> sb;
		i64 a = parseMilli(sa); // 1000*A
		i64 b = parseMilli(sb); // 1000*B
		lc.add({b, a * 1000});  // fee_millionths = b*s + a*1000
	}
	int M;
	cin >> M;
	for (int i = 0; i < M; i++) {
		string st;
		cin >> st;
		i64 s = parseMilli(st); // 1000*t
		i64 feeMicro = lc.query(s);
		i64 feeMilli = (feeMicro + 500) / 1000; // round half up
		cout << feeMilli / 1000 << '.';
		cout << setw(3) << setfill('0') << (feeMilli % 1000) << "\n";
		cout << setfill(' ');
	}
	return 0;
}
