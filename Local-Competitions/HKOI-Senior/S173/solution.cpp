// S173 Monster GO
// Radar results tell, for each monster, whether its cave is in each
// radar's set. The radars are sufficient iff all caves have distinct
// membership vectors. Maintain the partition of caves by their
// membership vector over the radars seen so far; each new radar splits
// every class into members inside and outside its set. The first prefix
// where every class is a singleton is the answer.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	if (N == 1) {
		cout << 0 << "\n";
		return 0;
	}
	vector<int> cls(N, 0);
	vector<int> clsSize;
	clsSize.push_back(N);
	long long nonSingle = N; // caves in classes of size >= 2
	vector<int> caves;
	caves.reserve(1024);
	for (int k = 1; k <= M; k++) {
		int L;
		cin >> L;
		caves.resize(L);
		for (int i = 0; i < L; i++) {
			cin >> caves[i];
			caves[i]--;
		}
		sort(caves.begin(), caves.end(),
		     [&](int a, int b) { return cls[a] < cls[b]; });
		for (int i = 0; i < L; ) {
			int j = i;
			int c = cls[caves[i]];
			while (j < L && cls[caves[j]] == c) j++;
			int g = j - i;
			if (g < clsSize[c]) {
				int old = clsSize[c];
				if (old >= 2) nonSingle -= old;
				clsSize[c] = old - g;
				if (clsSize[c] >= 2) nonSingle += clsSize[c];
				int nid = (int)clsSize.size();
				clsSize.push_back(g);
				if (g >= 2) nonSingle += g;
				for (int t = i; t < j; t++) cls[caves[t]] = nid;
			}
			i = j;
		}
		if (nonSingle == 0) {
			cout << k << "\n";
			return 0;
		}
	}
	cout << "Impossible\n";
	return 0;
}
