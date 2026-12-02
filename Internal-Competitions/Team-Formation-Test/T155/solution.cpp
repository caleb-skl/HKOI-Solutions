// T154 Barcode Scanner / T155 Barcode Scanner (samples)
// Decode the EAN-13 barcode in a 300x400 greyscale image (given as
// 300 lines of 400 integers) and print digits 2..13.
// Pipeline (all decodes are checksum-validated, so false positives
// are essentially impossible; results are combined by voting):
//   1. Horizontal scan rows of three image variants (raw, column-
//      averaged which kills speckle noise because bars are vertical,
//      Gaussian-smoothed) with a guard-pattern scanline decoder.
//   2. A span decoder: locate the barcode's column extent from the
//      column dark-profile, then sample each row across that span.
//   3. An angle fan of scanlines (-45..+45 degrees) for rotated
//      barcodes, on the raw and smoothed images.
// Fallback (no checksum-valid decode): per-module majority bits
// across rows, decoded chunk-wise by nearest code, for partial
// credit under the task's LCS scoring.
#include <bits/stdc++.h>
using namespace std;

static const char* L[10] = {"0001101","0011001","0010011","0111101","0100011","0110001","0101111","0111011","0110111","0001011"};
static const char* G[10] = {"0100111","0110011","0011011","0100001","0011101","0111001","0000101","0010001","0001001","0010111"};
static const char* R[10] = {"1110010","1100110","1101100","1000010","1011100","1001110","1010000","1000100","1001000","1110100"};
static const char* PAR[10] = {"LLLLLL","LLGLGG","LLGGLG","LLGGGL","LGLLGG","LGGLLG","LGGGLL","LGLGLG","LGLGGL","LGGLGL"};

static int findCode(const char* tab[10], const string& s) {
	for (int d = 0; d < 10; d++) if (s == tab[d]) return d;
	return -1;
}
// Decode a 95-bit string to 13 digits; empty string on failure.
static string decodeModules(const string& b) {
	if ((int)b.size() != 95) return "";
	if (b.compare(0, 3, "101") || b.compare(45, 5, "01010") || b.compare(92, 3, "101")) return "";
	int dig[12];
	string par;
	for (int k = 0; k < 6; k++) {
		string chunk = b.substr(3 + 7 * k, 7);
		int d = findCode(L, chunk);
		if (d >= 0) { dig[k] = d; par += 'L'; continue; }
		d = findCode(G, chunk);
		if (d >= 0) { dig[k] = d; par += 'G'; continue; }
		return "";
	}
	int first = -1;
	for (int d = 0; d < 10; d++) if (par == PAR[d]) first = d;
	if (first < 0) return "";
	for (int k = 0; k < 6; k++) {
		int d = findCode(R, b.substr(50 + 7 * k, 7));
		if (d < 0) return "";
		dig[6 + k] = d;
	}
	int sum = first;
	for (int i = 0; i < 12; i++) sum += dig[i] * ((i % 2 == 0) ? 3 : 1); // positions 2..13: even pos weight 3? see below
	// EAN-13 checksum: digits at odd positions (1-based from left, excluding
	// check digit) weight 1, even positions weight 3. Here dig[] holds
	// positions 2..13, so position p = i+2: weight 3 iff p even iff i even.
	if (sum % 10 != 0) return "";
	string out;
	out += char('0' + first);
	for (int d : dig) out += char('0' + d);
	return out;
}

static double percentile(vector<double> v, double q) {
	size_t i = (size_t)(q * (v.size() - 1));
	nth_element(v.begin(), v.begin() + i, v.end());
	return v[i];
}

// Guard-pattern scanline decoder on a 1-D signal.
static string decodeSignal(const vector<double>& vals) {
	int n = vals.size();
	double lo = percentile(vals, 0.05), hi = percentile(vals, 0.95);
	if (hi - lo < 25) return "";
	double thr = (lo + hi) / 2;
	struct Run { int isBar, start, len; };
	vector<Run> runs;
	for (int i = 0; i < n;) {
		int j = i;
		int b = vals[i] < thr ? 1 : 0;
		while (j < n && (vals[j] < thr ? 1 : 0) == b) j++;
		runs.push_back({b, i, j - i});
		i = j;
	}
	for (size_t ri = 0; ri + 2 < runs.size(); ri++) {
		if (!runs[ri].isBar) continue;
		int l1 = runs[ri].len, l2 = runs[ri + 1].len, l3 = runs[ri + 2].len;
		double w0 = (l1 + l2 + l3) / 3.0;
		if (w0 < 0.7) continue;
		if (max({l1, l2, l3}) > 2.3 * min({l1, l2, l3})) continue;
		int s = runs[ri].start;
		for (double ws : {1.0, 0.95, 1.05, 0.9, 1.1}) {
			double w = w0 * ws;
			if (s + 95 * w > n + 2) continue;
			string bits;
			for (int i2 = 0; i2 < 95; i2++) {
				int p = (int)llround(s + (i2 + 0.5) * w);
				if (p >= n) p = n - 1;
				bits += vals[p] < thr ? '1' : '0';
			}
			string r = decodeModules(bits);
			if (!r.empty()) return r;
			reverse(bits.begin(), bits.end());
			r = decodeModules(bits);
			if (!r.empty()) return r;
		}
	}
	return "";
}

static int otsu(const vector<vector<short>>& img) {
	long long hist[256] = {0};
	for (auto& row : img) for (short v : row) hist[v]++;
	double total = 300.0 * 400.0;
	double sum = 0;
	for (int i = 0; i < 256; i++) sum += i * hist[i];
	double sumB = 0, wB = 0, best = -1;
	int thr = 128;
	for (int i = 0; i < 256; i++) {
		wB += hist[i];
		if (wB == 0) continue;
		double wF = total - wB;
		if (wF == 0) break;
		sumB += i * (double)hist[i];
		double mF = (sum - sumB) / wF, mB = sumB / wB;
		double bc = wB * wF * (mB - mF) * (mB - mF);
		if (bc > best) { best = bc; thr = i; }
	}
	return thr;
}

static vector<vector<double>> toDouble(const vector<vector<short>>& img) {
	vector<vector<double>> out(300, vector<double>(400));
	for (int i = 0; i < 300; i++) for (int j = 0; j < 400; j++) out[i][j] = img[i][j];
	return out;
}
static vector<vector<double>> colAverage(const vector<vector<double>>& img, int k) {
	vector<vector<double>> out(300, vector<double>(400, 0));
	for (int j = 0; j < 400; j++) {
		double run = 0;
		for (int i = 0; i < 300; i++) {
			run += img[i][j];
			if (i >= k) run -= img[i - k][j];
			out[i][j] = run / min(i + 1, k);
		}
	}
	return out;
}
static vector<vector<double>> gaussBlur(const vector<vector<double>>& img, double sigma) {
	int r = max(1, (int)(3 * sigma));
	vector<double> ker(2 * r + 1);
	double ks = 0;
	for (int i = -r; i <= r; i++) { ker[i + r] = exp(-i * i / (2 * sigma * sigma)); ks += ker[i + r]; }
	for (double& x : ker) x /= ks;
	vector<vector<double>> tmp(300, vector<double>(400, 0)), out(300, vector<double>(400, 0));
	for (int i = 0; i < 300; i++) for (int j = 0; j < 400; j++) {
		double s = 0;
		for (int d = -r; d <= r; d++) s += ker[d + r] * img[i][min(399, max(0, j + d))];
		tmp[i][j] = s;
	}
	for (int i = 0; i < 300; i++) for (int j = 0; j < 400; j++) {
		double s = 0;
		for (int d = -r; d <= r; d++) s += ker[d + r] * tmp[min(299, max(0, i + d))][j];
		out[i][j] = s;
	}
	return out;
}

// Span decoder on the raw image; adds votes.
static void spanDecode(const vector<vector<short>>& img, map<string, int>& votes) {
	int thr = otsu(img);
	double prof[400] = {0};
	for (int i = 0; i < 300; i++) for (int j = 0; j < 400; j++) if (img[i][j] < thr) prof[j] += 1;
	double mx = *max_element(prof, prof + 400);
	if (mx < 20) return;
	int c0 = -1, c1 = -1;
	for (int j = 0; j < 400; j++) if (prof[j] >= 0.35 * mx) { if (c0 < 0) c0 = j; c1 = j; }
	if (c0 < 0 || c1 - c0 + 1 < 60) return;
	double span = c1 - c0 + 1;
	auto gauss = gaussBlur(toDouble(img), 1.0);
	auto avg = colAverage(toDouble(img), 9);
	for (int variant = 0; variant < 3; variant++) {
		for (int r = 0; r < 300; r++) {
			vector<double> row(400);
			for (int j = 0; j < 400; j++) row[j] = variant == 0 ? img[r][j] : (variant == 1 ? gauss[r][j] : avg[r][j]);
			double lo = percentile(row, 0.05), hi = percentile(row, 0.95);
			if (hi - lo < 25) continue;
			double t2 = (lo + hi) / 2;
			for (double expand : {-2.0, -1.0, 0.0, 1.0, 2.0}) {
				double w = (span + expand * span / 95.0) / 95.0;
				double start = c0 - expand * span / 95.0 / 2;
				string bits;
				for (int i2 = 0; i2 < 95; i2++) {
					int p = (int)llround(start + (i2 + 0.5) * w);
					if (p < 0 || p >= 400) { bits = ""; break; }
					bits += row[p] < t2 ? '1' : '0';
				}
				if (bits.empty()) continue;
				string d = decodeModules(bits);
				if (!d.empty()) votes[d]++;
				reverse(bits.begin(), bits.end());
				d = decodeModules(bits);
				if (!d.empty()) votes[d]++;
			}
		}
	}
}

static double sampleBilinear(const vector<vector<double>>& img, double x, double y) {
	if (x < 0 || y < 0 || x >= 399 || y >= 299) return 255.0;
	int x0 = (int)x, y0 = (int)y;
	double fx = x - x0, fy = y - y0;
	return img[y0][x0] * (1 - fx) * (1 - fy) + img[y0][x0 + 1] * fx * (1 - fy)
	     + img[y0 + 1][x0] * (1 - fx) * fy + img[y0 + 1][x0 + 1] * fx * fy;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<vector<short>> img(300, vector<short>(400));
	for (int i = 0; i < 300; i++) for (int j = 0; j < 400; j++) { int v; cin >> v; img[i][j] = (short)v; }
	auto raw = toDouble(img);
	auto avg = colAverage(raw, 9);
	auto gau = gaussBlur(raw, 1.2);
	map<string, int> votes;
	auto topVotes = [&]() { int m = 0; for (auto& kv : votes) m = max(m, kv.second); return m; };
	for (auto* src : {&raw, &avg, &gau}) {
		for (int r = 0; r < 300; r++) {
			string d = decodeSignal((*src)[r]);
			if (!d.empty()) votes[d]++;
		}
		if (topVotes() >= 8) break;
	}
	if (votes.empty()) spanDecode(img, votes);
	if (votes.empty()) {
		// angle fan
		for (auto* src : {&raw, &gau}) {
			for (int deg = -45; deg <= 45 && votes.empty(); deg++) {
				double th = deg * M_PI / 180.0;
				double dx = cos(th), dy = sin(th), nx = -dy, ny = dx;
				for (int off = -150; off <= 150; off += 5) {
					double cx = 200 + nx * off, cy = 150 + ny * off;
					vector<double> vals;
					for (int t = -320; t <= 320; t++) vals.push_back(sampleBilinear(*src, cx + dx * t, cy + dy * t));
					string d = decodeSignal(vals);
					if (!d.empty()) votes[d]++;
				}
			}
			if (!votes.empty()) break;
		}
	}
	if (!votes.empty()) {
		string best;
		int bv = -1;
		for (auto& kv : votes) if (kv.second > bv) { bv = kv.second; best = kv.first; }
		cout << best.substr(1) << "\n";
		return 0;
	}
	// Fallback: consensus bits + nearest-code decoding (partial credit).
	vector<array<double, 95>> acc;
	for (int r = 0; r < 300; r++) {
		double lo = percentile(raw[r], 0.05), hi = percentile(raw[r], 0.95);
		if (hi - lo < 25) continue;
		double thr = (lo + hi) / 2;
		int x0 = -1, x1 = -1, cnt = 0;
		for (int j = 0; j < 400; j++) if (raw[r][j] < thr) { if (x0 < 0) x0 = j; x1 = j; cnt++; }
		if (cnt < 50 || x0 < 0) continue;
		double w = (x1 - x0 + 1) / 95.0;
		if (w < 1.0 || w > 6) continue;
		array<double, 95> bits{};
		for (int i2 = 0; i2 < 95; i2++) {
			int p = (int)llround(x0 + (i2 + 0.5) * w);
			bits[i2] = raw[r][min(399, p)] < thr ? 1 : 0;
		}
		acc.push_back(bits);
	}
	string out = "000000000000";
	if (!acc.empty()) {
		string cons;
		for (int i2 = 0; i2 < 95; i2++) {
			double mean = 0;
			for (auto& a : acc) mean += a[i2];
			cons += (mean / acc.size() >= 0.5) ? '1' : '0';
		}
		auto nearest = [](const char* tab[10], const string& s) {
			int bestD = 99, bd = 0;
			for (int d = 0; d < 10; d++) {
				int dist = 0;
				for (int i = 0; i < 7; i++) dist += tab[d][i] != s[i];
				if (dist < bestD) { bestD = dist; bd = d; }
			}
			return bd;
		};
		string digs;
		int bestCost = 1e9;
		for (int f = 0; f < 10; f++) {
			string cur;
			int cost = 0;
			for (int k = 0; k < 6; k++) {
				string chunk = cons.substr(3 + 7 * k, 7);
				const char** tab = PAR[f][k] == 'L' ? L : G;
				int d = nearest(tab, chunk);
				for (int i = 0; i < 7; i++) cost += tab[d][i] != chunk[i];
				cur += char('0' + d);
			}
			for (int k = 0; k < 6; k++) {
				string chunk = cons.substr(50 + 7 * k, 7);
				int d = nearest(R, chunk);
				for (int i = 0; i < 7; i++) cost += R[d][i] != chunk[i];
				cur += char('0' + d);
			}
			if (cost < bestCost) { bestCost = cost; digs = cur; }
		}
		out = digs;
	}
	cout << out << "\n";
	return 0;
}
