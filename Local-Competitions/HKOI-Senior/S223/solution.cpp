// S223 Pixel Math Puzzle
// Digits can only become digits and operators can only become operators
// (per the pixel table), so the token pattern of any reachable string is
// the same as the input's: numbers keep their lengths, operators stay
// operators, '=' stays. Each side is parsed as
//   expr = term (('+'|'-') term)*,  term = num (('*'|'/') num)*
// with standard precedence and exact rational arithmetic. For every
// subexpression we enumerate the set of achievable values (with one witness
// string each), then match a common value across the '='. Division by zero
// is treated as invalid. A side consisting of a single long number whose
// digit options explode combinatorially is handled by direct digit
// matching instead of enumeration.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

i128 igcd(i128 a, i128 b) {
	if (a < 0) a = -a;
	if (b < 0) b = -b;
	while (b != 0) { i128 t = a % b; a = b; b = t; }
	return a;
}

struct Frac {
	i128 n, d; // d > 0, reduced
	Frac() : n(0), d(1) {}
	Frac(i128 nn, i128 dd) { *this = make(nn, dd); }
	static Frac make(i128 nn, i128 dd) {
		Frac f;
		if (dd < 0) { nn = -nn; dd = -dd; }
		i128 g = igcd(nn, dd);
		if (g > 1) { nn /= g; dd /= g; }
		if (nn == 0) dd = 1;
		f.n = nn; f.d = dd;
		return f;
	}
	bool operator==(const Frac &o) const { return n == o.n && d == o.d; }
};
struct FracHash {
	size_t operator()(const Frac &f) const {
		uint64_t a = (uint64_t)(f.n >> 64) ^ (uint64_t)f.n;
		uint64_t b = (uint64_t)(f.d >> 64) ^ (uint64_t)f.d;
		return std::hash<uint64_t>()(a * 1000000007ULL ^ b + 0x9e3779b97f4a7c15ULL);
	}
};
Frac operator+(const Frac &a, const Frac &b) { return Frac::make(a.n * b.d + b.n * a.d, a.d * b.d); }
Frac operator-(const Frac &a, const Frac &b) { return Frac::make(a.n * b.d - b.n * a.d, a.d * b.d); }
Frac operator*(const Frac &a, const Frac &b) { return Frac::make(a.n * b.n, a.d * b.d); }
// returns false on division by zero
bool divFrac(const Frac &a, const Frac &b, Frac &out) {
	if (b.n == 0) return false;
	out = Frac::make(a.n * b.d, a.d * b.n);
	return true;
}

map<char, vector<char>> REPL = {
	{'0', {'0', '8'}},
	{'1', {'0', '1', '3', '4', '7', '8', '9'}},
	{'2', {'2', '8'}},
	{'3', {'3', '8', '9'}},
	{'4', {'4', '8', '9'}},
	{'5', {'5', '6', '8', '9'}},
	{'6', {'6', '8'}},
	{'7', {'0', '3', '7', '8', '9'}},
	{'8', {'8'}},
	{'9', {'8', '9'}},
	{'+', {'+'}},
	{'-', {'+', '-', '/'}},
	{'*', {'*'}},
	{'/', {'+', '/'}},
	{'=', {'='}},
};

const size_t CAP = 2000000;
using ValMap = unordered_map<Frac, string, FracHash>;

struct NumInfo {
	string orig;                 // original digit characters
	vector<vector<char>> opts;   // per-position replacement digits
};

// Enumerate all values of a number; false if it exceeds the cap.
bool enumNumber(const NumInfo &num, ValMap &out) {
	out.clear();
	// Cheap pre-check: if the raw combination count exceeds the cap, do not
	// start enumerating at all.
	{
		i128 combos = 1;
		for (auto &o : num.opts) {
			combos *= (i128)o.size();
			if (combos > (i128)CAP) return false;
		}
	}
	string cur = num.orig;
	function<bool(size_t)> dfs = [&](size_t pos) -> bool {
		if (pos == num.orig.size()) {
			i128 v = 0;
			for (char c : cur) v = v * 10 + (c - '0');
			out.emplace(Frac(v, 1), cur);
			return out.size() <= CAP;
		}
		for (char c : num.opts[pos]) {
			cur[pos] = c;
			if (!dfs(pos + 1)) return false;
		}
		return true;
	};
	return dfs(0);
}

// Can the number take the integer value v (v >= 0)? If yes, produce witness.
bool numberMatches(const NumInfo &num, i128 v, string &witness) {
	int len = (int)num.orig.size();
	string digits(len, '0');
	if (v < 0) return false;
	i128 t = v;
	for (int i = len - 1; i >= 0; i--) { digits[i] = char('0' + (int)(t % 10)); t /= 10; }
	if (t != 0) return false;
	witness = num.orig;
	for (int i = 0; i < len; i++) {
		bool ok = false;
		for (char c : num.opts[i]) if (c == digits[i]) { ok = true; break; }
		if (!ok) return false;
		witness[i] = digits[i];
	}
	return true;
}

struct Side {
	// tokens: numbers and ops alternating, starting and ending with a number
	vector<NumInfo> nums;
	vector<char> ops; // size = nums.size() - 1, original op chars
	bool valid = false;
};

Side parseSide(const string &s) {
	Side side;
	if (s.empty()) return side;
	size_t i = 0;
	while (i < s.size()) {
		if (!isdigit((unsigned char)s[i])) return side; // must start with digit
		NumInfo num;
		while (i < s.size() && isdigit((unsigned char)s[i])) {
			num.orig.push_back(s[i]);
			num.opts.push_back(REPL[s[i]]);
			i++;
		}
		side.nums.push_back(std::move(num));
		if (i < s.size()) {
			char op = s[i];
			if (op != '+' && op != '-' && op != '*' && op != '/') return side;
			side.ops.push_back(op);
			i++;
			if (i >= s.size()) return side; // trailing operator
		}
	}
	side.valid = true;
	return side;
}

// Evaluate a side into value -> witness string. Returns false if the
// enumeration exceeds the cap (caller may fall back if the side is a
// single number).
// The split into terms cannot be fixed in advance: a '-' may become '/'
// (joining two terms) and a '/' may become '+' (splitting a term). So the
// evaluation is a left-to-right state DP over (E, T) pairs, where the
// value of the prefix read so far is E + T and T is the current,
// still-open term (carrying its sign). Transitions for operator o and
// next number value v:
//   '+': (E + T, +v)   '-': (E + T, -v)   '*': (E, T * v)   '/': (E, T / v)
bool evalSide(const Side &side, ValMap &out) {
	vector<ValMap> numMaps(side.nums.size());
	for (size_t i = 0; i < side.nums.size(); i++)
		if (!enumNumber(side.nums[i], numMaps[i])) return false;

	using State = pair<Frac, Frac>; // (E, T)
	struct StateHash {
		size_t operator()(const State &s) const {
			FracHash h;
			return h(s.first) * 1000000007ULL ^ h(s.second);
		}
	};
	unordered_map<State, string, StateHash> cur, nxt;
	for (auto &kv : numMaps[0])
		cur.emplace(State{Frac(0, 1), kv.first}, kv.second);
	for (size_t k = 0; k < side.ops.size(); k++) {
		char origOp = side.ops[k];
		nxt.clear();
		for (char op : REPL[origOp]) {
			for (auto &st : cur) {
				const Frac &E = st.first.first, &T = st.first.second;
				for (auto &b : numMaps[k + 1]) {
					State ns;
					bool ok = true;
					if (op == '+') ns = {E + T, b.first};
					else if (op == '-') ns = {E + T, Frac::make(-b.first.n, b.first.d)};
					else if (op == '*') ns = {E, T * b.first};
					else { // '/'
						Frac q;
						if (divFrac(T, b.first, q)) ns = {E, q};
						else ok = false;
					}
					if (!ok) continue;
					string w = st.second + op + b.second;
					if (nxt.emplace(ns, w).second && nxt.size() > CAP) return false;
				}
			}
		}
		cur = std::move(nxt);
		if (cur.empty()) break;
	}
	out.clear();
	for (auto &st : cur) {
		Frac v = st.first.first + st.first.second;
		out.emplace(v, st.second);
	}
	return true;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string S;
	if (!(cin >> S)) return 0;
	size_t eq = S.find('=');
	if (eq == string::npos) { cout << "Impossible\n"; return 0; }
	Side L = parseSide(S.substr(0, eq));
	Side R = parseSide(S.substr(eq + 1));
	if (!L.valid || !R.valid) { cout << "Impossible\n"; return 0; }

	ValMap lm, rm;
	bool lok = evalSide(L, lm);
	bool rok = evalSide(R, rm);
	auto finish = [&](const string &lw, const string &rw) {
		cout << lw << "=" << rw << "\n";
	};
	if (lok && rok) {
		// iterate over the smaller map
		bool swapped = false;
		if (lm.size() > rm.size()) { swap(lm, rm); swapped = true; }
		for (auto &kv : lm) {
			auto it = rm.find(kv.first);
			if (it != rm.end()) {
				if (swapped) finish(it->second, kv.second);
				else finish(kv.second, it->second);
				return 0;
			}
		}
		cout << "Impossible\n";
		return 0;
	}
	// Fallback: one side failed enumeration. Only handled when the failed
	// side is a single number: match its digits against the other side's
	// achievable integer values.
	if (lok != rok) {
		const Side &numSide = lok ? R : L;
		const ValMap &other = lok ? lm : rm;
		if (numSide.nums.size() == 1 && numSide.ops.empty()) {
			for (auto &kv : other) {
				if (kv.first.d != 1) continue;
				string w;
				if (numberMatches(numSide.nums[0], kv.first.n, w)) {
					if (lok) finish(kv.second, w);
					else finish(w, kv.second);
					return 0;
				}
			}
		}
		cout << "Impossible\n";
		return 0;
	}
	// Both sides failed enumeration: only possible for two single numbers.
	if (L.nums.size() == 1 && L.ops.empty() && R.nums.size() == 1 && R.ops.empty()) {
		const NumInfo &a = L.nums[0], &b = R.nums[0];
		int la = (int)a.orig.size(), lb = (int)b.orig.size();
		int len = max(la, lb);
		string wa = a.orig, wb = b.orig;
		bool ok = true;
		for (int k = 0; k < len && ok; k++) { // k = position from the right
			bool found = false;
			for (char dc = '0'; dc <= '9' && !found; dc++) {
				bool oka = true, okb = true;
				int pa = la - 1 - k, pb = lb - 1 - k;
				if (pa >= 0) {
					oka = false;
					for (char c : a.opts[pa]) if (c == dc) oka = true;
				} else oka = (dc == '0');
				if (pb >= 0) {
					okb = false;
					for (char c : b.opts[pb]) if (c == dc) okb = true;
				} else okb = (dc == '0');
				if (oka && okb) {
					found = true;
					if (pa >= 0) wa[pa] = dc;
					if (pb >= 0) wb[pb] = dc;
				}
			}
			if (!found) ok = false;
		}
		if (ok) { finish(wa, wb); return 0; }
	}
	cout << "Impossible\n";
	return 0;
}
