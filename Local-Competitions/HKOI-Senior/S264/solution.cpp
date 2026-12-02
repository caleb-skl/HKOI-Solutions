// S264 Triangular Territories: a flag at (u, v) claims the
// downward triangle (cone) of cells (i, j) with i >= u and
// v <= j <= v + (i - u); later flags overwrite earlier ones.
// Read in reverse (painting order), each cone paints exactly
// its still-unpainted cells, so a colouring is achievable iff
// it can be painted cone by cone. Facts used (all verified
// against brute force for small N and by enumeration for
// larger N):
//  - the intersection of two cones is a cone; its apex is
//    (max(v1, v2) - min(v1 - u1, v2 - u2), max(v1, v2)).
//  - any cell count 0..T is the union of at most 2 cones, and
//    a pair with one cone on the left edge (v = 1) suffices;
//  - after any 2-cone union is painted, any remaining count
//    is paintable with at most 2 further cones (one on an
//    edge of the grid).
// Cases: one colour absent -> union of <= 2 cones (or a
// single cone when the budget is 1, forcing a triangular
// count). A = B = 1 -> both counts come from two cones and
// their overlap cone, whose side ranges over exactly
// [max(0, sr + sb - N), min(sr, sb)]. A = 1, B >= 2 (and
// symmetric) -> paint the many-colour first, or the single
// cone first, or carve the single cone with <= 2 many-colour
// cones inside it and paint the rest afterwards.
// A, B >= 2 -> paint one colour as a 2-cone union, then the
// other with <= 2 cones in what remains.
#include <bits/stdc++.h>
using namespace std;

int N;
long long Tr(long long s) { return s <= 0 ? 0 : s * (s + 1) / 2; }
struct Cone { int u, v; };
int sideOf(Cone c) { return N - c.u + 1; }

// side of the intersection cone of a and b (<= 0 if empty)
int overlapSide(Cone a, Cone b) {
	int jlo = max(a.v, b.v);
	int m = min(a.v - a.u, b.v - b.u);
	int i0 = jlo - m;
	return N - i0 + 1;
}
Cone overlapCone(Cone a, Cone b) { // valid only if overlapSide > 0
	int jlo = max(a.v, b.v);
	int m = min(a.v - a.u, b.v - b.u);
	return {jlo - m, jlo};
}

// |c \ union(U)|, |U| <= 2
long long paintSize(Cone c, const vector<Cone>& U) {
	long long res = Tr(sideOf(c));
	if (U.size() >= 1) res -= Tr(overlapSide(c, U[0]));
	if (U.size() >= 2) {
		res -= Tr(overlapSide(c, U[1]));
		if (overlapSide(c, U[0]) > 0)
			res += Tr(overlapSide(overlapCone(c, U[0]), U[1]));
	}
	return res;
}
long long paintUnion2(Cone c1, Cone c2, const vector<Cone>& U) {
	long long res = paintSize(c1, U) + paintSize(c2, U);
	if (overlapSide(c1, c2) > 0) res -= paintSize(overlapCone(c1, c2), U);
	return res;
}

vector<Cone> allCones, edgeCones;

optional<vector<Cone>> findUnion2(long long Y) {
	if (Y == 0) return vector<Cone>{};
	for (int s = 1; s <= N; s++)
		if (Tr(s) == Y) return vector<Cone>{{N - s + 1, 1}};
	for (int u1 = 1; u1 <= N; u1++) {
		Cone c1{u1, 1};
		long long s1 = Tr(sideOf(c1));
		for (Cone c2 : allCones) {
			if (s1 + Tr(sideOf(c2)) - Tr(overlapSide(c1, c2)) == Y)
				return vector<Cone>{c1, c2};
		}
	}
	return nullopt;
}

optional<vector<Cone>> findPaint2(const vector<Cone>& U, long long X) {
	if (X == 0) return vector<Cone>{};
	int T = (int)allCones.size();
	vector<long long> ps(T);
	for (int i = 0; i < T; i++) ps[i] = paintSize(allCones[i], U);
	for (int i = 0; i < T; i++)
		if (ps[i] == X) return vector<Cone>{allCones[i]};
	for (Cone c1 : edgeCones) {
		long long p1 = paintSize(c1, U);
		for (int i = 0; i < T; i++) {
			long long val = p1 + ps[i];
			if (overlapSide(c1, allCones[i]) > 0)
				val -= paintSize(overlapCone(c1, allCones[i]), U);
			if (val == X) return vector<Cone>{c1, allCones[i]};
		}
	}
	return nullopt;
}

// union of <= maxCones cones inside Cr with total size == target
optional<vector<Cone>> findUnionInside(Cone Cr, long long target, int maxCones) {
	if (target == 0) return vector<Cone>{};
	vector<Cone> inside;
	for (int u = Cr.u; u <= N; u++)
		for (int v = Cr.v; v <= min(u, u + Cr.v - Cr.u); v++)
			inside.push_back({u, v});
	for (Cone c : inside)
		if (Tr(sideOf(c)) == target) return vector<Cone>{c};
	if (maxCones >= 2) {
		for (int u = Cr.u; u <= N; u++) {
			Cone c1{u, Cr.v};
			long long s1 = Tr(sideOf(c1));
			for (Cone c2 : inside)
				if (s1 + Tr(sideOf(c2)) - Tr(overlapSide(c1, c2)) == target)
					return vector<Cone>{c1, c2};
		}
	}
	return nullopt;
}

// One colour has a single cone (target Xs), the other has budget Bm >= 2
// (target Xm). Returns painting-order steps (role, cone), role 0 = single
// colour, role 1 = many colour; or nullopt.
optional<vector<pair<int, Cone>>> oneVsMany(long long Xs, long long Xm, int Bm) {
	// (i) many colour painted first, single cone paints exactly Xs in the rest
	if (auto U = findUnion2(Xm)) {
		for (Cone c : allCones)
			if (paintSize(c, *U) == Xs) {
				vector<pair<int, Cone>> steps;
				for (Cone b : *U) steps.push_back({1, b});
				steps.push_back({0, c});
				return steps;
			}
	}
	// (ii) single cone first (Xs triangular), many colour paints the rest
	int sr = -1;
	for (int s = 1; s <= N; s++) if (Tr(s) == Xs) sr = s;
	if (sr > 0) {
		Cone Cr{N - sr + 1, 1};
		if (auto rest = findPaint2({Cr}, Xm); rest && (int)rest->size() <= Bm) {
			vector<pair<int, Cone>> steps;
			steps.push_back({0, Cr});
			for (Cone b : *rest) steps.push_back({1, b});
			return steps;
		}
	}
	// (iii) carve the single cone with <= 2 many-colour cones inside it
	int sstar = 1;
	while (sstar <= N && Tr(sstar) <= Xs) sstar++;
	for (int s2 = sstar; s2 <= min(N, sstar + 1); s2++) {
		Cone Cr{N - s2 + 1, 1};
		long long carve = Tr(s2) - Xs;
		for (int p = 1; p <= 2 && p <= Bm; p++) {
			auto cv = findUnionInside(Cr, carve, p);
			if (!cv) continue;
			long long rest = Xm - carve;
			int q = Bm - p;
			optional<vector<Cone>> after;
			if (rest == 0) after = vector<Cone>{};
			else if (q >= 2) after = findPaint2({Cr}, rest);
			else if (q == 1) {
				for (Cone c : allCones)
					if (paintSize(c, {Cr}) == rest) { after = vector<Cone>{c}; break; }
			}
			if (after) {
				vector<pair<int, Cone>> steps;
				for (Cone b : *cv) steps.push_back({1, b});
				steps.push_back({0, Cr});
				for (Cone b : *after) steps.push_back({1, b});
				return steps;
			}
		}
	}
	return nullopt;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long A, B, X, Y;
	if (!(cin >> N >> A >> B >> X >> Y)) return 0;
	for (int u = 1; u <= N; u++)
		for (int v = 1; v <= u; v++) allCones.push_back({u, v});
	for (int u = 1; u <= N; u++) {
		edgeCones.push_back({u, 1});
		if (u > 1) edgeCones.push_back({u, u});
	}
	auto impossible = []() { cout << -1 << "\n"; return 0; };
	if (X == 0 && Y == 0) { cout << 0 << "\n"; return 0; }
	if (X > 0 && A == 0) return impossible();
	if (Y > 0 && B == 0) return impossible();
	// placement-order output list: (colour char, cone)
	vector<pair<char, Cone>> out;
	auto emit = [&](const vector<pair<char, Cone>>& seq) {
		cout << seq.size() << "\n";
		for (auto& [ch, c] : seq) cout << ch << ' ' << c.u << ' ' << c.v << "\n";
		return 0;
	};
	if (Y == 0) { // red only
		if (A == 1) {
			int sr = -1;
			for (int s = 1; s <= N; s++) if (Tr(s) == X) sr = s;
			if (sr < 0) return impossible();
			return emit({{'R', {N - sr + 1, 1}}});
		}
		auto U = findUnion2(X);
		if (!U) return impossible();
		for (Cone c : *U) out.push_back({'R', c});
		return emit(out);
	}
	if (X == 0) { // blue only
		if (B == 1) {
			int sr = -1;
			for (int s = 1; s <= N; s++) if (Tr(s) == Y) sr = s;
			if (sr < 0) return impossible();
			return emit({{'B', {N - sr + 1, 1}}});
		}
		auto U = findUnion2(Y);
		if (!U) return impossible();
		for (Cone c : *U) out.push_back({'B', c});
		return emit(out);
	}
	// both colours present
	if (A == 1 && B == 1) {
		for (int sr = 0; sr <= N; sr++)
			for (int sb = 0; sb <= N; sb++) {
				int tlo = max(0, sr + sb - N), thi = min(sr, sb);
				for (int t = tlo; t <= thi; t++) {
					if (Tr(sr) - Tr(t) == X && Tr(sb) == Y) {
						Cone Cr{N - sr + 1, 1};
						int v = (sr >= sb) ? (t == sb ? 1 : sr - t + 1) : (sr - t + 1);
						Cone Cb{N - sb + 1, v};
						return emit({{'R', Cr}, {'B', Cb}});
					}
					if (Tr(sr) == X && Tr(sb) - Tr(t) == Y) {
						Cone Cb{N - sb + 1, 1};
						int v = (sb >= sr) ? (t == sr ? 1 : sb - t + 1) : (sb - t + 1);
						Cone Cr{N - sr + 1, v};
						return emit({{'B', Cb}, {'R', Cr}});
					}
				}
			}
		return impossible();
	}
	if (A == 1) { // single red, many blue
		auto steps = oneVsMany(X, Y, (int)B);
		if (!steps) return impossible();
		// painting order -> placement order is reversed; role 0 = R, role 1 = B
		for (int i = (int)steps->size() - 1; i >= 0; i--) {
			auto [role, c] = (*steps)[i];
			out.push_back({role == 0 ? 'R' : 'B', c});
		}
		return emit(out);
	}
	if (B == 1) { // single blue, many red: swap roles
		auto steps = oneVsMany(Y, X, (int)A);
		if (!steps) return impossible();
		for (int i = (int)steps->size() - 1; i >= 0; i--) {
			auto [role, c] = (*steps)[i];
			out.push_back({role == 0 ? 'B' : 'R', c});
		}
		return emit(out);
	}
	// A, B >= 2: paint blue first, red in the remainder (placement reversed)
	if (auto U = findUnion2(Y)) {
		if (auto red = findPaint2(*U, X)) {
			for (Cone c : *red) out.push_back({'R', c});
			for (Cone c : *U) out.push_back({'B', c});
			return emit(out);
		}
	}
	if (auto U = findUnion2(X)) {
		if (auto blue = findPaint2(*U, Y)) {
			for (Cone c : *blue) out.push_back({'B', c});
			for (Cone c : *U) out.push_back({'R', c});
			return emit(out);
		}
	}
	return impossible();
}
