#include <bits/stdc++.h>
using namespace std;
// M21A1 Connected Components: the number of regions the plane is
// divided into by the written word = 1 + (enclosed areas in letters).
int holes(char c) {
  switch (c) {
    case 'A': case 'D': case 'O': case 'P': case 'Q': case 'R': return 1;
    case 'B': return 2;
    case 'a': case 'b': case 'd': case 'e': case 'g': case 'o': case 'p': case 'q': return 1;
    case '0': case '6': case '9': return 1;
    case '8': return 2;
    default: return 0;
  }
}
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  string w;
  for (int i = 0; i < T; i++) {
    cin >> w;
    int h = 0;
    for (char c : w) h += holes(c);
    cout << h + 1 << "\n";
  }
  return 0;
}
