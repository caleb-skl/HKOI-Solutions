// T232 Challenge of Hanoi
// Commands are the 2^N - 1 moves of Hanoi(N, X -> Z via Y); command i is just
// a (from, to) rod pair and moves whatever disk is currently on top of `from`.
// A configuration is three 18-bit masks (bit d of mask[r] set iff disk d,
// 0 = smallest, sits on rod r); the top of a rod is its lowest set bit.
// sqrt decomposition over the command array: each block memoises, per entry
// configuration, the exit configuration and the first invalid position inside
// the block. update() range-flips visibility (lazy per block) and clears the
// memos of touched blocks.
#include <cstdint>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

int nD;                              // number of disks
int M;                               // number of commands = 2^nD - 1
std::vector<uint8_t> cmdFrom, cmdTo; // 1-indexed commands
std::vector<uint8_t> visBase;        // per-position visibility, before block lazy tag
const int B = 512;                   // block size
int nb;                              // number of blocks
std::vector<uint8_t> blockLazy;      // per-block visibility flip tag
uint32_t curMask[3];                 // current configuration

struct MemoVal {
  uint64_t out; // exit configuration (packed)
  int bad;      // first invalid position inside the block, 0 = none
};
std::vector<std::unordered_map<uint64_t, MemoVal>> memo;
const size_t MEMO_CAP = 4096; // per block; cleared on overflow

inline uint64_t pack(const uint32_t m[3]) {
  return (uint64_t)m[0] | ((uint64_t)m[1] << 18) | ((uint64_t)m[2] << 36);
}
inline void unpack(uint64_t k, uint32_t m[3]) {
  m[0] = (uint32_t)(k & 0x3FFFFu);
  m[1] = (uint32_t)((k >> 18) & 0x3FFFFu);
  m[2] = (uint32_t)((k >> 36) & 0x3FFFFu);
}
inline bool visible(int pos) { // pos is 1-indexed
  return (visBase[pos] ^ blockLazy[(pos - 1) / B]) != 0;
}
// Apply command `pos` to masks m; false (m unchanged) iff invalid.
inline bool applyCmd(int pos, uint32_t m[3]) {
  int a = cmdFrom[pos], b = cmdTo[pos];
  uint32_t ma = m[a];
  if (!ma) return false;                    // source rod empty
  int d = __builtin_ctz(ma);                // top disk of a
  uint32_t mb = m[b];
  if (mb && __builtin_ctz(mb) < d) return false; // larger onto smaller
  m[a] = ma & (ma - 1);
  m[b] = mb | (1u << d);
  return true;
}
inline void commit(const uint32_t m[3]) {
  curMask[0] = m[0];
  curMask[1] = m[1];
  curMask[2] = m[2];
}

void gen(int n, int from, int to, int aux, int &idx) {
  if (n == 0) return;
  gen(n - 1, from, aux, to, idx);
  cmdFrom[idx] = (uint8_t)from;
  cmdTo[idx] = (uint8_t)to;
  ++idx;
  gen(n - 1, aux, to, from, idx);
}

// Materialise block b's lazy tag into visBase.
inline void pushBlock(int b) {
  if (!blockLazy[b]) return;
  int L = b * B + 1, R = std::min(M, (b + 1) * B);
  for (int p = L; p <= R; ++p) visBase[p] ^= 1;
  blockLazy[b] = 0;
}

} // namespace

void init(int N) {
  nD = N;
  M = (1 << N) - 1;
  cmdFrom.assign(M + 2, 0);
  cmdTo.assign(M + 2, 0);
  int idx = 1;
  gen(N, 0, 2, 1, idx); // rods: X = 0, Y = 1, Z = 2; tower X -> Z via Y
  visBase.assign(M + 2, 1);
  nb = (M + B - 1) / B;
  blockLazy.assign(nb, 0);
  memo.assign(nb, std::unordered_map<uint64_t, MemoVal>());
  curMask[0] = (1u << N) - 1;
  curMask[1] = 0;
  curMask[2] = 0;
}

void update(int l, int r) {
  int bl = (l - 1) / B, br = (r - 1) / B;
  if (bl == br) {
    pushBlock(bl);
    for (int p = l; p <= r; ++p) visBase[p] ^= 1;
    memo[bl].clear();
    return;
  }
  // left partial block
  pushBlock(bl);
  int endL = (bl + 1) * B;
  for (int p = l; p <= endL; ++p) visBase[p] ^= 1;
  memo[bl].clear();
  // right partial block
  pushBlock(br);
  int startR = br * B + 1;
  for (int p = startR; p <= r; ++p) visBase[p] ^= 1;
  memo[br].clear();
  // whole blocks in between: lazy flip only
  for (int b = bl + 1; b <= br - 1; ++b) {
    blockLazy[b] ^= 1;
    memo[b].clear();
  }
}

int execute(int l) {
  int b = (l - 1) / B;
  int blockEnd = std::min(M, (b + 1) * B);
  uint32_t m[3] = {curMask[0], curMask[1], curMask[2]};
  for (int p = l; p <= blockEnd; ++p) {
    if (!visible(p)) continue;
    if (!applyCmd(p, m)) {
      commit(m);
      return p;
    }
  }
  commit(m);
  for (++b; b < nb; ++b) {
    int L = b * B + 1, R = std::min(M, (b + 1) * B);
    uint64_t key = pack(curMask);
    auto &mp = memo[b];
    auto it = mp.find(key);
    if (it != mp.end()) {
      unpack(it->second.out, curMask);
      if (it->second.bad) return it->second.bad;
      continue;
    }
    uint32_t mm[3] = {curMask[0], curMask[1], curMask[2]};
    int bad = 0;
    for (int p = L; p <= R; ++p) {
      if (!visible(p)) continue;
      if (!applyCmd(p, mm)) {
        bad = p;
        break;
      }
    }
    uint64_t out = pack(mm);
    if (mp.size() >= MEMO_CAP) mp.clear();
    mp[key] = MemoVal{out, bad};
    unpack(out, curMask);
    if (bad) return bad;
  }
  return 0;
}
