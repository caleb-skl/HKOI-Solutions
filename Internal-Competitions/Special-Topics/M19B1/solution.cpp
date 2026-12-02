#include <memory>
#include <random>
#include <types.h>
#include <game_util.h>

using namespace std;
using namespace game;

// Greedy Blokus Duo strategy (archive implementation for M19B1/M19B3).
// Score is the number of covered squares, so the strategy maximises
// placed squares while expanding its own diagonal frontier and
// shrinking the opponent's:
//   eval = 10 * pieceSize + 1.0 * myCorners - 1.6 * oppCorners
//          + 2.0 * blockedOppCorners
// where a "corner" is an empty cell diagonally adjacent to a colour
// and not edge-adjacent to it (a potential anchor for a future piece).
// When few moves remain (<= 60 candidates), exact opponent mobility
// from game_util::GetValidMoves replaces the corner proxy.
namespace PLAYER {

class PlayerImpl : public Player {
private:
  int me_;
  shared_ptr<Game> game_;
  mt19937 g_;

  static int pieceSize(const Piece& pc) {
    Shape s = pc.shape();
    int n = 0;
    for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) n += s[i][j] ? 1 : 0;
    return n;
  }
  // count anchor corners for `pl` on board b; also count how many of
  // them are covered by the cells in `cover` (a placed piece's cells)
  static int corners(const Board& b, int pl) {
    static const int dr[4] = {-1, -1, 1, 1};
    static const int dc[4] = {-1, 1, -1, 1};
    static const int er[4] = {-1, 1, 0, 0};
    static const int ec[4] = {0, 0, -1, 1};
    int cnt = 0;
    for (int r = 0; r < 14; r++) for (int c = 0; c < 14; c++) {
      if (b[r][c]) continue;
      bool edge = false, diag = false;
      for (int k = 0; k < 4; k++) {
        int r2 = r + er[k], c2 = c + ec[k];
        if (r2 >= 0 && r2 < 14 && c2 >= 0 && c2 < 14 && b[r2][c2] == pl) edge = true;
        int r3 = r + dr[k], c3 = c + dc[k];
        if (r3 >= 0 && r3 < 14 && c3 >= 0 && c3 < 14 && b[r3][c3] == pl) diag = true;
      }
      if (diag && !edge) cnt++;
    }
    return cnt;
  }
  static bool isCornerOf(const Board& b, int r, int c, int pl) {
    static const int dr[4] = {-1, -1, 1, 1};
    static const int dc[4] = {-1, 1, -1, 1};
    static const int er[4] = {-1, 1, 0, 0};
    static const int ec[4] = {0, 0, -1, 1};
    if (b[r][c]) return false;
    bool edge = false, diag = false;
    for (int k = 0; k < 4; k++) {
      int r2 = r + er[k], c2 = c + ec[k];
      if (r2 >= 0 && r2 < 14 && c2 >= 0 && c2 < 14 && b[r2][c2] == pl) edge = true;
      int r3 = r + dr[k], c3 = c + dc[k];
      if (r3 >= 0 && r3 < 14 && c3 >= 0 && c3 < 14 && b[r3][c3] == pl) diag = true;
    }
    return diag && !edge;
  }

public:
  void initialize(int player_number, shared_ptr<Game> game, int seed) {
    me_ = player_number;
    game_ = game;
    g_ = mt19937(seed);
  }

  Move move(const vector<Move>& valid_moves) {
    Board board = game_->board();
    int opp = 3 - me_;
    int oppCornersBefore = corners(board, opp);
    bool exact = (int)valid_moves.size() <= 60;
    PieceList myUsed = game_->used_pieces(me_);
    PieceList oppUsed = game_->used_pieces(opp);
    double bestScore = -1e100;
    Move best = valid_moves[0];
    for (const Move& mv : valid_moves) {
      Board nb = game_util::ApplyMove(board, mv);
      int sz = pieceSize(mv.piece());
      // opponent corners destroyed by covering them
      Shape s = mv.piece().shape();
      int blocked = 0;
      for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) if (s[i][j]) {
        int r = mv.r() + i - 2, c = mv.c() + j - 2;
        if (isCornerOf(board, r, c, opp)) blocked++;
      }
      double sc = 10.0 * sz + 1.0 * corners(nb, me_) + 2.0 * blocked;
      if (exact) {
        PieceList myUsedAfter = myUsed; myUsedAfter[mv.piece().name()] = true;
        int myMob = (int)game_util::GetValidMoves(nb, me_, myUsedAfter).size();
        int oppMob = (int)game_util::GetValidMoves(nb, opp, oppUsed).size();
        sc += 0.35 * myMob - 0.55 * oppMob;
      } else {
        sc -= 1.6 * corners(nb, opp);
      }
      sc += uniform_real_distribution<double>(0.0, 0.01)(g_);
      if (sc > bestScore) { bestScore = sc; best = mv; }
    }
    (void)oppCornersBefore;
    return best;
  }
};

unique_ptr<Player> get() {
  return unique_ptr<Player>(new PlayerImpl());
}

}
