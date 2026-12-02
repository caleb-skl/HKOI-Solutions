extern "C" {
  void chooseCorridor(int x);
  void placeFlag();
  void removeFlag();
  int countFlags();
  bool detectDeadEnd();

  void reportRooms(int N);
  void reportCorridor(int u, int v);

  void explore(int maxN, int L, int F, bool D);
}

// T182 Cave Exploration.
//
// Empirical grader semantics (verified against the sample grader; the
// printed statement example describes the offset differently):
// if the arm points at the corridor with cyclic index rho in the current
// room, chooseCorridor(x) enters the corridor with index (rho + x) mod deg.
// In particular chooseCorridor(1) always enters the corridor immediately
// clockwise after the one just traversed. Repeatedly calling
// chooseCorridor(1) therefore performs the classic Euler tour of the tree:
// every corridor is traversed exactly twice (once in each direction) and
// the walk returns to the start room after 2(N-1) steps.
//
// Protocol: mark the start room with a flag. Walk with chooseCorridor(1).
// On arriving at a room, countFlags() tells whether it was visited before:
// an unvisited room is a new child of the current room (record the edge,
// mark it, descend); a visited room reached from a non-start room is the
// current room's parent (backtrack). Stepping out of the start room into
// an already-visited room means the tour is complete.
//
// This needs one flag per room in the worst case, so it covers the
// subtasks with F >= N (subtasks 1-5 of the live-last variant).

#include <vector>

static std::vector<int> st;                 // stack of room ids, 0-based
static std::vector<std::pair<int,int>> edges;

void explore(int maxN, int L, int F, bool D) {
	(void)maxN; (void)L; (void)F; (void)D;
	edges.clear();
	st.clear();
	placeFlag();                 // mark the start room (id 0)
	st.push_back(0);
	int roomCount = 1;
	int cur = 0;
	while (true) {
		chooseCorridor(1);
		int flags = countFlags();
		if (cur == 0 && flags >= 1) break;   // tour complete
		if (flags >= 1) {
			// Backtrack to the parent of cur.
			st.pop_back();
			cur = st.back();
		} else {
			// First visit: a new child of cur.
			int v = roomCount++;
			edges.push_back({cur, v});
			placeFlag();
			st.push_back(v);
			cur = v;
		}
	}
	reportRooms(roomCount);
	for (auto &e : edges) reportCorridor(e.first + 1, e.second + 1);
}
