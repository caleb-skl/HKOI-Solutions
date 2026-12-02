#include <bits/stdc++.h>
using namespace std;

int N;
int winRow[105];          // winner row of column j (0 = front, 1 = back)
int colState[105];        // 0 = none placed, 1 = winner placed, 2 = both placed
bool filled[2][105];
int LF[2];                // leftmost filled position per row (N+1 = none)
int rho[2];               // records still needed per row
vector<pair<int,int>> order; // placement order (slots), first placed = largest value
long long nodes = 0;
const long long NODE_CAP = 4000000;

struct Change { int r, j, oldLF; bool isRecord, wasWinner; };
vector<Change> trail;

bool slotAvailable(int r, int j, bool& isWinner) {
	if (filled[r][j]) return false;
	if (winRow[j] == r) { isWinner = true; return colState[j] == 0; }
	isWinner = false; return colState[j] == 1;
}
void placeSlot(int r, int j, bool isWinner, bool isRecord) {
	trail.push_back({r, j, LF[r], isRecord, isWinner});
	filled[r][j] = true;
	colState[j] = isWinner ? 1 : 2;
	order.emplace_back(r, j);
	if (isRecord) { LF[r] = j; rho[r]--; }
}
void rollback(int checkpoint) {
	while ((int)trail.size() > checkpoint) {
		Change ch = trail.back(); trail.pop_back();
		filled[ch.r][ch.j] = false;
		colState[ch.j] = ch.wasWinner ? 0 : 1;
		order.pop_back();
		if (ch.isRecord) { LF[ch.r] = ch.oldLF; rho[ch.r]++; }
	}
}
bool deadCheck() {
	for (int r = 0; r < 2; r++) {
		if (rho[r] > LF[r] - 1) return true;
		if (rho[r] == 0) {
			for (int j = 1; j < LF[r]; j++) if (!filled[r][j]) return true;
		}
	}
	return false;
}
bool dfs() {
	if (++nodes > NODE_CAP) return false;
	int checkpoint = (int)trail.size();
	// closure: place every available non-record slot (safe: they stay non-record,
	// do not change LF/rho, and only unlock losers)
	bool progress = true;
	while (progress) {
		progress = false;
		for (int r = 0; r < 2; r++) for (int j = 1; j <= N; j++) {
			bool isW;
			if (slotAvailable(r, j, isW) && j > LF[r]) { placeSlot(r, j, isW, false); progress = true; }
		}
	}
	if (deadCheck()) { rollback(checkpoint); return false; }
	if ((int)order.size() == 2 * N) {
		if (rho[0] == 0 && rho[1] == 0) return true;
		rollback(checkpoint); return false;
	}
	// branch over available record slots
	vector<pair<int,int>> cands; // (j, r)
	int cntRow[2] = {0, 0};
	for (int r = 0; r < 2; r++) {
		if (rho[r] == 0) continue;
		for (int j = 1; j <= N; j++) {
			bool isW;
			if (slotAvailable(r, j, isW) && j < LF[r] && j >= rho[r]) { cands.emplace_back(j, r); cntRow[r]++; }
		}
	}
	sort(cands.begin(), cands.end(), [&](const pair<int,int>& a, const pair<int,int>& b) {
		if (cntRow[a.second] != cntRow[b.second]) return cntRow[a.second] < cntRow[b.second];
		return a.first > b.first;
	});
	for (auto& cd : cands) {
		int j = cd.first, r = cd.second;
		bool isW; slotAvailable(r, j, isW);
		int cp2 = (int)trail.size();
		placeSlot(r, j, isW, true);
		if (dfs()) return true;
		rollback(cp2);
		if (nodes > NODE_CAP) break;
	}
	rollback(checkpoint);
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int F, L;
	if (!(cin >> N >> F >> L)) return 0;
	vector<int> C(N + 1);
	for (int j = 1; j <= N; j++) { cin >> C[j]; winRow[j] = C[j] == 1 ? 0 : 1; }
	int R1, R2;
	cin >> R1 >> R2;
	vector<pair<int,int>> splits;
	if (R1 != -1) {
		splits.emplace_back(N - R1, N - R2);
	} else {
		int tot = 2 * N - L; // KF + KB
		for (int kf = max(1, tot - N); kf <= min(N, tot - 1); kf++) splits.emplace_back(kf, tot - kf);
	}
	for (auto [KF, KB] : splits) {
		if (KF < 1 || KF > N || KB < 1 || KB > N) continue;
		memset(colState, 0, sizeof(colState));
		memset(filled, 0, sizeof(filled));
		LF[0] = LF[1] = N + 1;
		rho[0] = KF; rho[1] = KB;
		order.clear(); trail.clear(); nodes = 0;
		if (dfs()) {
			vector<int> front(N + 1), back(N + 1);
			for (int k = 0; k < (int)order.size(); k++) {
				int val = 2 * N - k;
				auto [r, j] = order[k];
				if (r == 0) front[j] = val; else back[j] = val;
			}
			for (int j = 1; j <= N; j++) { if (j > 1) cout << ' '; cout << front[j]; }
			cout << '\n';
			for (int j = 1; j <= N; j++) { if (j > 1) cout << ' '; cout << back[j]; }
			cout << '\n';
			return 0;
		}
	}
	cout << -1 << '\n';
	return 0;
}
