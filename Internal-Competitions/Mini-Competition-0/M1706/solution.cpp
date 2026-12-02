// M1706 Anniversary Gifts
// Gifts land on positions (i*K) mod N; with g = gcd(N, K),
// N' = N/g, K' = K/g, the array read in position order is
// a_j = (j * t) mod N' (j = 0..N'-1), where t is the
// inverse of K' modulo N'.  Its inversion parity is the
// sign of the multiplication-by-t permutation of Z_{N'}
// (Zolotarev): for odd N' the sign is the Jacobi symbol
// (t | N'); if N' = 2 * odd it is always +1; if 4 | N' it
// is +1 iff t = 1 (mod 4) (the odd part contributes a
// squared Jacobi symbol).  Even inversions -> the first
// player faces an even-length game and the player who
// cannot move wins, so even -> Yuju, odd -> Yerin.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 egcd(int64 a, int64 b, int64& x, int64& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    int64 x1, y1;
    int64 g = egcd(b, a % b, x1, y1);
    x = y1; y = x1 - y1 * (a / b);
    return g;
}

// Jacobi symbol (a | n) for odd positive n
int jacobi(int64 a, int64 n) {
    if (n == 1) return 1;
    a %= n;
    if (a < 0) a += n;
    int res = 1;
    while (a != 0) {
        while (a % 2 == 0) {
            a /= 2;
            int r = (int)(n % 8);
            if (r == 3 || r == 5) res = -res;
        }
        swap(a, n);
        if (a % 4 == 3 && n % 4 == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int64 N, K;
        cin >> N >> K;
        int64 g = std::gcd(N, K);
        int64 Np = N / g, Kp = K / g;
        int sign = 1;
        if (Np > 1) {
            int64 x, y;
            egcd(Kp, Np, x, y);
            int64 t = ((x % Np) + Np) % Np; // inverse of K' mod N'
            int e = 0;
            int64 odd = Np;
            while (odd % 2 == 0) { odd /= 2; e++; }
            if (e == 0) sign = jacobi(t, Np);
            else if (e == 1) sign = 1;
            else sign = (t % 4 == 1) ? 1 : -1;
        }
        cout << (sign > 0 ? "Yuju" : "Yerin") << "\n";
    }
    return 0;
}
