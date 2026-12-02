#include <bits/stdc++.h>
using namespace std;

namespace Grader {
	void report_edge(int n, int m, long long w);
}
using ::Grader::report_edge;

class Submission {
public:
	// Anti-SPFA grid: R rows x 3 columns, vertex id = i * 3 + j + 1.
	// Edges: right (weight 0), down (weight 1), and a wrap edge from
	// the end of each row to the start of the next row (weight 0).
	// A FIFO SPFA pops each vertex about R / 2 times on this graph:
	// with R = 83333, N = 249999 and M = 499994 that is ~10^10 pops.
	int generate_hack_case() {
		const int R = 83333, C = 3;
		auto id = [&](int i, int j) { return i * C + j + 1; };
		for (int i = 0; i < R; i++) {
			for (int j = 0; j < C; j++) {
				if (j + 1 < C) report_edge(id(i, j), id(i, j + 1), 0);
				if (i + 1 < R) report_edge(id(i, j), id(i + 1, j), 1);
				if (i + 1 < R && j == C - 1) report_edge(id(i, j), id(i + 1, 0), 0);
			}
		}
		return R * C;
	}
};

#ifndef IN_GRADER
int generate_hack_case() {
	Submission x = Submission();
	int n = x.generate_hack_case();
	return n;
}
#endif
