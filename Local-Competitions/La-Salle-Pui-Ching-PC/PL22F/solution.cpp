// PL22F - Fall Guys
// A squad's qualification is monotone in its own score
// (raising it never hurts) and antitone in every other
// squad's score, so squad i can qualify iff it qualifies
// when its own remaining players take the best finishing
// points and everyone else falls, and it can fail iff it
// fails when its own players all fall and the others take
// the points. For the others, the number reaching a score
// threshold is maximised greedily: hand the next-best
// points to the squad closest to the threshold. i fails
// iff at least M others finish above it, or at least M
// others finish at-or-above it with at least one strictly
// above (the tie-elimination rule). The qualifying set is
// determined iff no squad can both qualify and fail.
#include <bits/stdc++.h>
using namespace std;

int N, M;

// qualifying set for a final score vector, per the tie rules
static vector<char> qualifySet(const vector<int>& score) {
	vector<int> s = score;
	sort(s.begin(), s.end(), greater<int>());
	int v = s[M - 1];
	vector<char> q(N, 0);
	if (M < N && s[M] < v) {
		for (int i = 0; i < N; i++) q[i] = score[i] >= v;
	} else if (s[0] == v) { // top M+1 all tied at v: they all qualify
		for (int i = 0; i < N; i++) q[i] = score[i] >= v;
	} else { // tie at the M-th score: the tied group is eliminated
		for (int i = 0; i < N; i++) q[i] = score[i] > v;
	}
	return q;
}

// Maximise #{j != exclude : cur[j] + gain[j] >= target}; values are
// the remaining finishing points in decreasing order. Optionally
// returns the gains. Each value goes to the unfilled squad with
// the smallest remaining need.
static int greedyCount(const vector<int>& cur, const vector<int>& rem,
	const vector<int>& values, int target, int exclude,
	vector<int>* outGains = nullptr) {
	int n = cur.size();
	vector<int> gains(n, 0), caps = rem;
	for (int v : values) {
		int best = -1, bestNeed = INT_MAX;
		for (int j = 0; j < n; j++) {
			if (j == exclude || caps[j] == 0) continue;
			int need = target - cur[j] - gains[j];
			if (need > 0 && need < bestNeed) {
				bestNeed = need;
				best = j;
			}
		}
		if (best < 0) break;
		gains[best] += v;
		caps[best]--;
	}
	if (outGains) *outGains = gains;
	int cnt = 0;
	for (int j = 0; j < n; j++)
		if (j != exclude && cur[j] + gains[j] >= target) cnt++;
	return cnt;
}

// Can squad i fail to qualify (its remaining players all fall)?
static bool canFail(const vector<int>& cur, const vector<int>& rem,
	const vector<int>& values, int i) {
	int x = cur[i];
	// route 1: at least M others end strictly above x
	if (greedyCount(cur, rem, values, x + 1, i) >= M) return true;
	// route 2: at least M others end >= x, at least one strictly above
	vector<int> gains;
	int cntG = greedyCount(cur, rem, values, x, i, &gains);
	if (cntG >= M) {
		for (int j = 0; j < N; j++)
			if (j != i && cur[j] + gains[j] > x) return true;
	}
	// designate each squad in turn to be the one that exceeds x
	for (int s = 0; s < N; s++) {
		if (s == i || rem[s] == 0) continue;
		int need = x + 1 - cur[s];
		if (need <= 0) continue;
		int g = 0, used = 0;
		while (used < (int)values.size() && used < rem[s] && g < need) {
			g += values[used];
			used++;
		}
		if (g < need) continue;
		vector<int> cur2 = cur, rem2 = rem;
		cur2[s] += g;
		rem2[s] -= used;
		vector<int> rest(values.begin() + used, values.end());
		if (greedyCount(cur2, rem2, rest, x, i) >= M) return true;
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int mParam;
	if (!(cin >> N >> mParam)) return 0;
	M = mParam;
	vector<int> cur(N, 0), rem(N, 4);
	int F;
	cin >> F;
	for (int r = 1; r <= F; r++) {
		int a;
		cin >> a;
		--a;
		cur[a] += 4 * N - r + 1;
		rem[a]--;
	}
	int S;
	cin >> S;
	for (int j = 0; j < S; j++) {
		int b;
		cin >> b;
		--b;
		rem[b]--;
	}
	int R = 0;
	for (int v : rem) R += v;
	vector<int> values;
	for (int j = 0; j < R; j++) values.push_back(4 * N - F - j);
	for (int i = 0; i < N; i++) {
		// most favourable outcome for i: its players finish first
		vector<int> scores = cur;
		int gain = 0;
		for (int j = 0; j < rem[i]; j++) gain += values[j];
		scores[i] += gain;
		bool canQualify = qualifySet(scores)[i];
		if (canQualify && canFail(cur, rem, values, i)) {
			cout << "No\n";
			return 0;
		}
	}
	cout << "Yes\n";
	return 0;
}
