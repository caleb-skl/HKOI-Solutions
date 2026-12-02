#include <vector>

std::vector<std::pair<int, int>> analyze_monsters(int N);
std::vector<long long> surrender(long long D);

std::vector<std::pair<int, int>> analyze_monsters(int N) {
  const long long DA = 689140411152479LL;
  const long long DB = 715275761808563LL;
  std::vector<long long> S0 = surrender(0);
  std::vector<long long> SA = surrender(DA);
  std::vector<long long> SB = surrender(DB);
  std::vector<std::pair<int, int>> P(N);
  for (int i = 0; i < N; i++) {
    long long qa = SA[i] - S0[i];
    long long qb = SB[i] - S0[i];
    for (int T = 1; T <= 100; T++) {
      long long fa = DA / T, fb = DB / T;
      if (qa % fa != 0) continue;
      long long X = qa / fa;
      if (X == 0 || X < -1000 || X > 1000) continue;
      if (X * fb == qb) { P[i] = {(int)X, T}; break; }
    }
  }
  return P;
}
