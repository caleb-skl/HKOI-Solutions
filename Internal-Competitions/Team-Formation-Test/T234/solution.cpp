#include <string>
using namespace std;

void append_move(int t, int x);
void append_store(int t, int v);
void append_and(int t, int x, int y);
void append_or(int t, int x, int y);
void append_xor(int t, int x, int y);
void append_not(int t, int x);
void append_left(int t, int x, int p);
void append_right(int t, int x, int p);
void append_add(int t, int x, int y);
void append_f(int t, int x);
void append_mult(int t, int x, int y);
void append_mod(int t, int x, int y);
void append_cmp(int t, int x, int y);
void append_print(int t);
void append_message(std::string msg);

// ---------------- emitter framework ----------------
// r[0] holds X on entry and must hold f(X) at the end.
// Perm registers: allocated from 1 upward, hold long-lived values.
// Temp registers: pool 6000..9999, recycled by treset() after each statement.
static int NR = 1;
static int TP = 6000;
static int perm() { return NR++; }
static int tmp() { return TP++; }
static void treset() { TP = 6000; }
static int keep(int t) { int r = perm(); append_move(r, t); return r; }

static int ZERO, ONE, ALL1, C255, C256;

static int cst(int v) { int r = tmp(); append_store(r, v); return r; }
static int mov(int a) { int r = tmp(); append_move(r, a); return r; }
static int ADD(int a, int b) { int r = tmp(); append_add(r, a, b); return r; }
static int AND(int a, int b) { int r = tmp(); append_and(r, a, b); return r; }
static int OR(int a, int b) { int r = tmp(); append_or(r, a, b); return r; }
static int XOR(int a, int b) { int r = tmp(); append_xor(r, a, b); return r; }
static int NOT(int a) { int r = tmp(); append_not(r, a); return r; }
static int SHL(int a, int p) { int r = tmp(); append_left(r, a, p); return r; }
static int SHR(int a, int p) { int r = tmp(); append_right(r, a, p); return r; }
static int FCALL(int a) { int r = tmp(); append_f(r, a); return r; }
static int NEG(int a) { return ADD(NOT(a), ONE); }          // -a mod 65536
static int SUB(int a, int b) { return ADD(a, NEG(b)); }     // a-b mod 65536

// ---------------- masks and selects ----------------
// iszero_mask: 65535 if v==0 else 0
static int iszero_mask(int v) {
    int t = mov(v);
    t = OR(t, SHR(t, 8)); t = OR(t, SHR(t, 4));
    t = OR(t, SHR(t, 2)); t = OR(t, SHR(t, 1));
    int bit = AND(t, ONE);            // 1 iff v != 0
    return ADD(bit, ALL1);            // bit-1: (v!=0)->0, (v==0)->65535
}
static int eq_mask(int a, int b) { return iszero_mask(XOR(a, b)); }
static int neq_mask(int a, int b) { return NOT(eq_mask(a, b)); }
static int select(int mask, int a, int b) { return OR(AND(a, mask), AND(b, NOT(mask))); }

// byte_ge_bit: for u,v < 256 returns 0/1 value, 1 iff u >= v
static int byte_ge_bit(int u, int v) {
    int d = SUB(ADD(u, C256), v);     // in [1,511]; >= 256 iff u >= v
    return AND(SHR(d, 8), ONE);
}
static int nz_bit(int v) {            // v < 256 -> 1 iff v != 0
    int t = mov(v);
    t = OR(t, SHR(t, 4)); t = OR(t, SHR(t, 2)); t = OR(t, SHR(t, 1));
    return AND(t, ONE);
}
static int ge_bit(int a, int b) {     // 16-bit a,b -> 0/1, 1 iff a >= b
    int ha = SHR(a, 8), hb = SHR(b, 8);
    int la = AND(a, C255), lb = AND(b, C255);
    int geh = byte_ge_bit(ha, hb);
    int eqh = XOR(nz_bit(XOR(ha, hb)), ONE);
    int gel = byte_ge_bit(la, lb);
    int inner = OR(AND(gel, eqh), XOR(eqh, ONE));   // eqh ? gel : 1
    return AND(geh, inner);
}
static int ge_mask(int a, int b) { return NEG(ge_bit(a, b)); }
static int lt_mask(int a, int b) { return NOT(ge_mask(a, b)); }
static int lt_bit(int a, int b) { return AND(lt_mask(a, b), ONE); }
static int eq_bit(int a, int b) { return AND(eq_mask(a, b), ONE); }
static int neq_bit(int a, int b) { return AND(neq_mask(a, b), ONE); }

// ---------------- arithmetic ----------------
// mul8: a,b < 256 -> a*b (< 65536). Result in a fresh perm.
static int mul8(int a, int b) {
    a = keep(a); b = keep(b); treset();
    int acc = perm(); append_move(acc, ZERO);
    for (int k = 0; k < 8; k++) {
        int bit = AND(SHR(b, k), ONE);
        int term = AND(SHL(a, k), NEG(bit));
        int na = ADD(acc, term);
        append_move(acc, na); treset();
    }
    return acc;
}
// mul_const: a * c (c compile-time), caller guarantees product < 65536. Fresh perm.
static int mul_const(int a, int c) {
    a = keep(a); treset();
    int acc = perm(); append_move(acc, ZERO);
    for (int k = 0; (c >> k) > 0; k++) if (c & (1 << k)) {
        int na = ADD(acc, SHL(a, k));
        append_move(acc, na); treset();
    }
    return acc;
}
// multhi: (V * Mc) >> 16 for V < 65536, Mc < 131072 (compile-time).
static int multhi(int V, int Mc) {
    V = keep(V); treset();
    int m2 = (Mc >> 16) & 1, m1 = (Mc >> 8) & 255, m0 = Mc & 255;
    int v1 = keep(SHR(V, 8)); treset();
    int v0 = keep(AND(V, C255)); treset();
    int p00 = mul_const(v0, m0);
    int pa = mul_const(v1, m0);
    int pb = mul_const(v0, m1);
    int pc = mul_const(v1, m1);
    int wlo = ADD(pa, pb);
    int whi = lt_bit(wlo, pa);                       // carry of pa+pb
    int c2 = AND(SHR(ADD(AND(wlo, C255), SHR(p00, 8)), 8), ONE);
    int hi = ADD(pc, ADD(SHL(whi, 8), ADD(SHR(wlo, 8), c2)));
    if (m2) hi = ADD(hi, V);
    return hi;
}
// mod_const: V % p where (V*Mc)>>shift == V/p for all V (verified offline).
static int mod_const(int V, int p, int Mc, int shift) {
    V = keep(V); treset();
    int q = SHR(multhi(V, Mc), shift - 16);
    return SUB(V, mul_const(q, p));
}
// divrem: V % d for runtime d in [1,256], V < 65536. Result in a fresh perm.
static int divrem(int V, int d) {
    V = keep(V); d = keep(d); treset();
    int rem = perm(); append_move(rem, ZERO);
    for (int k = 15; k >= 0; k--) {
        int bit = AND(SHR(V, k), ONE);
        int nr = OR(SHL(rem, 1), bit);
        int res = select(ge_mask(nr, d), SUB(nr, d), nr);
        append_move(rem, res); treset();
    }
    return rem;
}
// divmod: returns {quotient, remainder} perms for V / d, d in [1,256].
static void divmod(int V, int d, int& quoP, int& remP) {
    V = keep(V); d = keep(d); treset();
    int rem = perm(); append_move(rem, ZERO);
    int quo = perm(); append_move(quo, ZERO);
    for (int k = 15; k >= 0; k--) {
        int bit = AND(SHR(V, k), ONE);
        int nr = OR(SHL(rem, 1), bit);
        int ge = ge_mask(nr, d);
        int res = select(ge, SUB(nr, d), nr);
        append_move(rem, res);
        int nq = OR(SHL(quo, 1), AND(ge, ONE));
        append_move(quo, nq); treset();
    }
    quoP = quo; remP = rem;
}

// ---------------- shared data ----------------
static int G[256], IDX[256], SC[256];

static void build_G() {
    for (int e = 1; e < 256; e++) {
        int idx = AND(ADD(mov(0), cst(e)), C255);   // (X + e) mod 256, never X
        IDX[e] = keep(idx); treset();
        G[e] = keep(FCALL(IDX[e])); treset();
    }
    G[0] = ZERO; IDX[0] = ZERO;
}
// muxG: value of G at runtime position e (0..255). Returns a temp.
static int muxG(int e) {
    e = keep(e); treset();
    int cur[256];
    for (int j = 0; j < 256; j++) cur[j] = G[j];
    int n = 256;
    for (int lvl = 0; lvl < 8; lvl++) {
        int mask = keep(NEG(AND(SHR(e, lvl), ONE))); treset();
        for (int j = 0; j < n / 2; j++) {
            int v = select(mask, cur[2 * j + 1], cur[2 * j]);
            append_move(SC[j], v); treset();
        }
        n /= 2;
        for (int j = 0; j < n; j++) cur[j] = SC[j];
    }
    return mov(cur[0]);
}
// value_at: f at runtime index idx (must not be X). Returns a temp.
static int value_at(int idx) {
    int e = AND(SUB(idx, mov(0)), C255);
    return muxG(e);
}

// ---------------- S = 1 : f(i) = (A*i) mod B ----------------
static void build_S1() {
    build_G();
    int f1 = keep(value_at(ONE)); treset();
    int f2 = keep(value_at(cst(2))); treset();

    // ---- Path A (X != 1): a = f(1); D_e = a*IDX[e] - G[e] = B*floor(a*IDX[e]/B) >= 0
    int aA = f1;
    int Dmin = perm(); append_store(Dmin, 65535);
    int prod = mul8(aA, IDX[1]);                    // a * IDX[1]
    for (int e = 1; e < 256; e++) {
        int D = SUB(prod, G[e]);
        int take = AND(neq_mask(D, ZERO), lt_mask(D, Dmin));
        int nm = select(take, D, Dmin);
        append_move(Dmin, nm);
        if (e < 255) {
            int wrap = eq_mask(IDX[e + 1], ZERO);
            int np = select(wrap, ZERO, ADD(prod, aA));
            append_move(prod, np);
        }
        treset();
    }
    // candidates c = Dmin (k=1), c = Dmin/2 (k=2); first fully verified wins
    int foundA = perm(); append_move(foundA, ZERO);
    int bA = perm(); append_move(bA, ZERO);
    static const int CHK1[9] = {3, 4, 5, 6, 7, 8, 64, 128, 255};
    static const int CHK2[3] = {3, 128, 255};
    for (int k = 1; k <= 2; k++) {
        int cP = (k == 1) ? Dmin : keep(SHR(Dmin, 1));
        treset();
        int valid = perm(); append_move(valid, ONE);
        if (k == 2) { int v = AND(mov(valid), eq_bit(SHL(cP, 1), Dmin)); append_move(valid, v); treset(); }
        { int v = AND(mov(valid), lt_bit(ONE, cP)); append_move(valid, v); treset(); }
        { int v = AND(mov(valid), lt_bit(cP, cst(257))); append_move(valid, v); treset(); }
        { int v = AND(mov(valid), lt_bit(aA, cP)); append_move(valid, v); treset(); }
        const int* CHK = (k == 1) ? CHK1 : CHK2;
        int nchk = (k == 1) ? 9 : 3;
        for (int ci = 0; ci < nchk; ci++) {
            int e = CHK[ci];
            int rem = divrem(mul8(aA, IDX[e]), cP);
            int v = AND(mov(valid), AND(eq_bit(rem, G[e]), lt_bit(G[e], cP)));
            append_move(valid, v); treset();
        }
        int take = AND(iszero_mask(foundA), NEG(mov(valid)));
        int nb = select(take, cP, bA); append_move(bA, nb);
        int nf = select(take, ONE, foundA); append_move(foundA, nf);
        treset();
    }
    int ansA = divrem(mul8(aA, mov(0)), bA); treset();
    int ansAeff = perm();
    {
        int allzero = eq_mask(Dmin, cst(65535));
        int inner = select(eq_mask(aA, ZERO), ZERO, mov(0));
        int v = select(allzero, inner, mov(ansA));
        append_move(ansAeff, v); treset();
    }

    // ---- Path B (X == 1): recover B from running differences, then A.
    // Running differences |j*f(2) - 2*f(j)| are multiples of B; their minimum
    // positive value is provably B or 2B (quotient |2*floor(aj/B) - j*floor(2a/B)|,
    // which is 2 at j = ceil(B/A) when floor(2A/B) = 0, and 1 at j = 3 otherwise).
    int DminB = perm(); append_store(DminB, 65535);
    {
        int prod2 = mul8(f2, IDX[1]);               // f(2) * IDX[1]
        for (int e = 1; e < 256; e++) {
            int t2 = SHL(G[e], 1);                  // 2 * f(IDX[e])
            int ge512 = nz_bit(SHR(prod2, 9));      // prod2 >= 512 > t2 => not lt
            int a1 = AND(SHR(prod2, 8), ONE), b1 = AND(SHR(t2, 8), ONE);
            int ltlo = XOR(byte_ge_bit(AND(prod2, C255), AND(t2, C255)), ONE);
            int lthi = AND(b1, XOR(a1, ONE));
            int eqhi = XOR(XOR(a1, b1), ONE);
            int lt = AND(XOR(ge512, ONE), OR(lthi, AND(eqhi, ltlo)));
            int ab = select(NEG(lt), SUB(t2, prod2), SUB(prod2, t2));
            int take = AND(neq_mask(ab, ZERO), lt_mask(ab, DminB));
            int nm = select(take, ab, DminB);
            append_move(DminB, nm);
            if (e < 255) {
                int wrap = eq_mask(IDX[e + 1], ZERO);
                int np = select(wrap, ZERO, ADD(prod2, f2));
                append_move(prod2, np);
            }
            treset();
        }
    }
    int foundB = perm(); append_move(foundB, ZERO);
    int aB = perm(); append_move(aB, ZERO);
    static const int CHKB[6] = {2, 3, 64, 128, 192, 255};
    for (int k = 1; k <= 2; k++) {
        int cP, remP;
        divmod(DminB, cst(k), cP, remP); treset();
        int cok = perm(); append_move(cok, ONE);
        { int v = AND(mov(cok), eq_bit(remP, ZERO)); append_move(cok, v); treset(); }
        { int v = AND(mov(cok), lt_bit(ONE, cP)); append_move(cok, v); treset(); }
        { int v = AND(mov(cok), lt_bit(cP, cst(257))); append_move(cok, v); treset(); }
        for (int t = 0; t <= 1; t++) {
            int sumP = (t == 0) ? f2 : keep(ADD(f2, cP));
            treset();
            int avalP = keep(SHR(sumP, 1)); treset();
            int valid = perm(); append_move(valid, cok);
            { int v = AND(mov(valid), XOR(AND(sumP, ONE), ONE)); append_move(valid, v); treset(); }
            { int v = AND(mov(valid), lt_bit(avalP, cP)); append_move(valid, v); treset(); }
            for (int ci = 0; ci < 6; ci++) {
                int e = CHKB[ci];
                int rem = divrem(mul8(avalP, IDX[e]), cP);
                int v = AND(mov(valid), AND(eq_bit(rem, G[e]), lt_bit(G[e], cP)));
                append_move(valid, v); treset();
            }
            int take = AND(iszero_mask(foundB), NEG(mov(valid)));
            int na = select(take, avalP, aB); append_move(aB, na);
            int nf = select(take, ONE, foundB); append_move(foundB, nf);
            treset();
        }
    }
    int ansB = keep(select(iszero_mask(foundB),
                      select(eq_mask(f2, ZERO), ZERO, SHR(f2, 1)),
                      mov(aB)));
    treset();

    int ans = select(eq_mask(mov(0), ONE), ansB, mov(ansAeff));
    append_move(0, ans); treset();
}

// ---------------- S = 2 : f(i) = A^i mod B, B prime <= 251 ----------------
struct PrimeMagic { int p, M, shift; };
static const PrimeMagic PM[23] = {
    {251, 33421, 23}, {241, 4351, 20}, {239, 35099, 23}, {233, 36003, 23},
    {229, 4579, 20}, {227, 73909, 24}, {223, 75235, 24}, {211, 39757, 23},
    {199, 21077, 22}, {197, 21291, 22}, {193, 86929, 24}, {191, 2745, 19},
    {181, 23173, 22}, {179, 2929, 19}, {173, 96979, 24}, {167, 100463, 24},
    {163, 6433, 20}, {157, 53431, 23}, {151, 27777, 22}, {149, 14075, 21},
    {139, 30175, 22}, {137, 61231, 23}, {131, 16009, 21}
};
static void build_S2() {
    build_G();
    int A2 = keep(value_at(ONE)); treset();
    int g2 = keep(value_at(cst(2))); treset();
    int g3 = keep(value_at(cst(3))); treset();

    // d' = min index d in [1,255]\{X} with f(d) = 1; 300 if none
    int DP = perm(); append_store(DP, 300);
    for (int e = 1; e < 256; e++) {
        int take = AND(eq_mask(G[e], ONE), neq_mask(IDX[e], ZERO));
        int cand = select(take, IDX[e], DP);
        int nd = select(lt_mask(cand, DP), cand, DP);
        append_move(DP, nd); treset();
    }
    // max queried value
    int MX = perm(); append_move(MX, ZERO);
    for (int e = 1; e < 256; e++) {
        int nv = select(lt_mask(MX, G[e]), G[e], MX);
        append_move(MX, nv); treset();
    }
    int gDm1 = keep(value_at(SUB(DP, ONE))); treset();
    int gDm2 = keep(value_at(SUB(DP, cst(2)))); treset();
    int gDm3 = keep(value_at(SUB(DP, cst(3)))); treset();
    int ansDown = keep(value_at(SUB(mov(0), DP))); treset();
    int ansUp = keep(muxG(mov(DP))); treset();

    // E_j = g_j * g_{d'-j} - 1 is a multiple of B (hard-case B recovery)
    int E1 = keep(SUB(mul8(A2, gDm1), ONE)); treset();
    int E2 = keep(SUB(mul8(g2, gDm2), ONE)); treset();
    int E3 = keep(SUB(mul8(g3, gDm3), ONE)); treset();
    int v1P = keep(neq_bit(SUB(DP, ONE), mov(0))); treset();
    int v2P = keep(neq_bit(SUB(DP, cst(2)), mov(0))); treset();
    int v3P = keep(neq_bit(SUB(DP, cst(3)), mov(0))); treset();
    int RD8 = keep(SUB(mul8(A2, G[8]), G[9])); treset();
    int vRP = keep(neq_bit(IDX[8], cst(255))); treset();

    int foundP = perm(); append_move(foundP, ZERO);
    int BREC = perm(); append_move(BREC, ZERO);
    for (int pi = 0; pi < 23; pi++) {
        int p = PM[pi].p, M = PM[pi].M, sh = PM[pi].shift;
        int pass = perm(); append_store(pass, 1);
        { int v = AND(mov(pass), lt_bit(MX, cst(p))); append_move(pass, v); treset(); }
        { int chk = eq_bit(mod_const(E1, p, M, sh), ZERO);
          int b = OR(AND(chk, NEG(mov(v1P))), AND(ONE, NOT(NEG(mov(v1P)))));
          int v = AND(mov(pass), b); append_move(pass, v); treset(); }
        { int chk = eq_bit(mod_const(E2, p, M, sh), ZERO);
          int b = OR(AND(chk, NEG(mov(v2P))), AND(ONE, NOT(NEG(mov(v2P)))));
          int v = AND(mov(pass), b); append_move(pass, v); treset(); }
        { int chk = eq_bit(mod_const(E3, p, M, sh), ZERO);
          int b = OR(AND(chk, NEG(mov(v3P))), AND(ONE, NOT(NEG(mov(v3P)))));
          int v = AND(mov(pass), b); append_move(pass, v); treset(); }
        { int chk = eq_bit(mod_const(RD8, p, M, sh), ZERO);
          int b = OR(AND(chk, NEG(mov(vRP))), AND(ONE, NOT(NEG(mov(vRP)))));
          int v = AND(mov(pass), b); append_move(pass, v); treset(); }
        int take = AND(iszero_mask(foundP), NEG(mov(pass)));
        int nb = select(take, cst(p), BREC); append_move(BREC, nb);
        int nf = select(take, ONE, foundP); append_move(foundP, nf);
        treset();
    }
    int ansHB = divrem(mul8(A2, G[255]), BREC); treset();

    // final case selection (cases are disjoint)
    int Xv = mov(0);
    int existsM = neq_mask(DP, cst(300));
    int downM = AND(existsM, lt_mask(DP, Xv));
    int upM = AND(existsM, AND(lt_mask(Xv, DP), lt_mask(ADD(Xv, DP), C256)));
    int hardM = AND(existsM, AND(lt_mask(Xv, DP), ge_mask(ADD(Xv, DP), C256)));
    int hardaM = AND(hardM, eq_mask(DP, SHL(Xv, 1)));
    int ansHA = select(eq_mask(G[1], A2), ONE, SUB(ADD(G[1], A2), ONE));
    int ans = mov(ansHB);
    ans = select(hardaM, ansHA, ans);
    ans = select(upM, mov(ansUp), ans);
    ans = select(downM, mov(ansDown), ans);
    ans = select(NOT(existsM), ONE, ans);
    append_move(0, ans); treset();
}

void construct_instructions(int S) {
    NR = 1; TP = 6000;
    ZERO = perm();                              // never written: stays 0
    ONE = keep(cst(1)); treset();
    ALL1 = keep(cst(65535)); treset();
    C255 = keep(cst(255)); treset();
    C256 = keep(cst(256)); treset();
    for (int j = 0; j < 256; j++) SC[j] = perm();
    if (S == 1) build_S1(); else build_S2();
}
