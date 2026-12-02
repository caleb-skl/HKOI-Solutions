#include <bits/stdc++.h>
using namespace std;
// M21A7 Rainbow Scrabble: a letter scores its position in the
// rainbow - R(ed)=1, O(range)=2, Y(ellow)=3, G(reen)=4, B(lue)=5,
// I(ndigo)=6, V(iolet)=7; every other character (incl. '_') scores 0.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  string s;
  for (int i = 0; i < T; i++) {
    cin >> s;
    int score = 0;
    for (char c : s) {
      switch (c) {
        case 'R': score += 1; break;
        case 'O': score += 2; break;
        case 'Y': score += 3; break;
        case 'G': score += 4; break;
        case 'B': score += 5; break;
        case 'I': score += 6; break;
        case 'V': score += 7; break;
        default: break;
      }
    }
    cout << score << "\n";
  }
  return 0;
}
