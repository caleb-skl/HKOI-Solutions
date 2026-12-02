// M0522 Cubes
// Faces are numbered as in the statement's diagram: 1 = top,
// 6 = bottom, and 2, 3, 4, 5 around the sides in cyclic
// order (opposite pairs 1-6, 2-4, 3-5).  Assign 3D normals
//   1: +Y, 6: -Y, 2: +Z, 3: +X, 4: -Z, 5: -X
// and enumerate the 24 rotation matrices (signed permutation
// matrices with determinant +1); each induces a permutation
// pi of the faces, and a rotated copy of C1 is C1 o pi.
// Print the first rotated copy consistent with every painted
// face of C2.  The diagram fixes the opposite pairs and the
// cyclic order but its chirality is the one thing a drawing
// can leave ambiguous, so if no proper rotation matches, the
// 24 improper (determinant -1) permutations are tried as a
// fallback -- exactly one chirality can be the intended one,
// and a solution is guaranteed to exist.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> C1(6), C2(6);
    for (int i = 0; i < 6; i++) if (!(cin >> C1[i])) return 0;
    for (int i = 0; i < 6; i++) if (!(cin >> C2[i])) return 0;
    // normals per face (index 0..5 for faces 1..6)
    const int nrm[6][3] = {
        {0, 1, 0},   // 1 top
        {0, 0, 1},   // 2 front
        {1, 0, 0},   // 3 right
        {0, 0, -1},  // 4 back
        {-1, 0, 0},  // 5 left
        {0, -1, 0},  // 6 bottom
    };
    auto faceOf = [&](int x, int y, int z) {
        for (int f = 0; f < 6; f++)
            if (nrm[f][0] == x && nrm[f][1] == y && nrm[f][2] == z) return f;
        return -1;
    };
    // all signed permutation matrices, split by determinant
    vector<array<int, 6>> rots, improps;
    array<int, 3> perm = {0, 1, 2};
    do {
        for (int mask = 0; mask < 8; mask++) {
            int sgn[3];
            for (int i = 0; i < 3; i++) sgn[i] = (mask >> i & 1) ? -1 : 1;
            // matrix M with M[i][perm[i]] = sgn[i]; det = sign(perm) * prod(sgn)
            int inv = 0;
            for (int i = 0; i < 3; i++) for (int j = i + 1; j < 3; j++) if (perm[i] > perm[j]) inv++;
            int det = ((inv % 2) ? -1 : 1) * sgn[0] * sgn[1] * sgn[2];
            // rotation sends normal n to M n; pi[f] = face whose
            // normal maps onto face f's normal, i.e. apply M^{-1}:
            // with D[f] = C1[pi[f]] we need M n_{pi[f]} = n_f.
            array<int, 6> pi;
            for (int f = 0; f < 6; f++) {
                // find source normal ns with M ns = nrm[f]:
                // (M ns)[i] = sgn[i] * ns[perm[i]] = nrm[f][i]
                // => ns[perm[i]] = sgn[i] * nrm[f][i]
                int ns[3];
                for (int i = 0; i < 3; i++) ns[perm[i]] = sgn[i] * nrm[f][i];
                pi[f] = faceOf(ns[0], ns[1], ns[2]);
            }
            if (det == 1) rots.push_back(pi);
            else improps.push_back(pi);
        }
    } while (next_permutation(perm.begin(), perm.end()));

    auto tryGroup = [&](const vector<array<int, 6>>& group) -> bool {
        for (auto& pi : group) {
            bool ok = true;
            for (int f = 0; f < 6; f++)
                if (C2[f] != 0 && C1[pi[f]] != C2[f]) { ok = false; break; }
            if (ok) {
                for (int f = 0; f < 6; f++) {
                    if (f) cout << ' ';
                    cout << C1[pi[f]];
                }
                cout << "\n";
                return true;
            }
        }
        return false;
    };
    if (tryGroup(rots)) return 0;
    tryGroup(improps);
    return 0;
}
