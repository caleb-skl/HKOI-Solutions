// PL21I - Inno Per Gli Sconfitti
// Each favourite school must finish with strictly more
// Likes than every non-favourite school. Only favourites
// can gain Likes, so if M is the largest Like count among
// non-favourites, favourite f needs max(0, M + 1 - A_f)
// extra Likes, independently of the others.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> A(N + 1);
	for (int i = 1; i <= N; i++) cin >> A[i];
	int X, Y, Z;
	cin >> X >> Y >> Z;
	vector<char> fav(N + 1, 0);
	fav[X] = fav[Y] = fav[Z] = 1;
	long long M = 0;
	for (int i = 1; i <= N; i++) if (!fav[i]) M = max(M, A[i]);
	long long ans = 0;
	for (int f : {X, Y, Z}) ans += max(0LL, M + 1 - A[f]);
	cout << ans << "\n";
	return 0;
}
