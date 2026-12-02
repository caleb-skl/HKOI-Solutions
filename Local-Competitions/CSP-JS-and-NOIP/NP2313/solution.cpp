// NP2313 結構體 (struct)
// Direct simulation of C struct layout. Types store
// size, alignment and member offsets. Elements are
// placed in order, each start aligned up. Op 3 descends
// by member names; op 4 finds the element whose
// interval contains the address (elements are disjoint
// and sorted by start) and descends by binary search
// over member intervals — an address falling in
// padding yields ERR.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
struct TypeInfo {
	int64 size = 0, align = 1;
	vector<string> memberType; // per member
	vector<string> memberName;
	vector<int64> memberOff;
};
unordered_map<string, int> typeId;
vector<TypeInfo> types;
struct Elem { string name; int type; int64 start; };
vector<Elem> elems;
unordered_map<string, int> elemId;

int64 alignUp(int64 x, int64 a) { return (x + a - 1) / a * a; }

int main() {
	if (!freopen("struct.in", "r", stdin)) return 0;
	if (!freopen("struct.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	// primitive types 0..3
	const char* primNames[4] = {"byte", "short", "int", "long"};
	const int64 primSize[4] = {1, 2, 4, 8};
	for (int i = 0; i < 4; i++) {
		TypeInfo t; t.size = primSize[i]; t.align = primSize[i];
		typeId[primNames[i]] = (int)types.size();
		types.push_back(t);
	}
	int n;
	if (!(cin >> n)) return 0;
	int64 curEnd = 0;
	for (int op_i = 0; op_i < n; op_i++) {
		int op; cin >> op;
		if (op == 1) {
			string s; int k;
			cin >> s >> k;
			TypeInfo t;
			int64 off = 0, al = 1;
			for (int i = 0; i < k; i++) {
				string mt, mn; cin >> mt >> mn;
				const TypeInfo& m = types[typeId[mt]];
				al = max(al, m.align);
				off = alignUp(off, m.align);
				t.memberType.push_back(mt);
				t.memberName.push_back(mn);
				t.memberOff.push_back(off);
				off += m.size;
			}
			t.align = al;
			t.size = alignUp(off, al);
			typeId[s] = (int)types.size();
			types.push_back(t);
			cout << t.size << ' ' << t.align << "\n";
		} else if (op == 2) {
			string tn, nm; cin >> tn >> nm;
			const TypeInfo& t = types[typeId[tn]];
			int64 start = alignUp(curEnd, t.align);
			elemId[nm] = (int)elems.size();
			elems.push_back({nm, typeId[tn], start});
			curEnd = start + t.size;
			cout << start << "\n";
		} else if (op == 3) {
			string path; cin >> path;
			// split by '.'
			vector<string> parts;
			string cur;
			for (char ch : path) {
				if (ch == '.') { parts.push_back(cur); cur.clear(); }
				else cur += ch;
			}
			parts.push_back(cur);
			const Elem& e = elems[elemId[parts[0]]];
			int64 addr = e.start;
			int tid = e.type;
			for (size_t i = 1; i < parts.size(); i++) {
				const TypeInfo& t = types[tid];
				for (size_t j = 0; j < t.memberName.size(); j++) {
					if (t.memberName[j] == parts[i]) {
						addr += t.memberOff[j];
						tid = typeId[t.memberType[j]];
						break;
					}
				}
			}
			cout << addr << "\n";
		} else { // op == 4
			int64 addr; cin >> addr;
			string answer = "ERR";
			// find element containing addr: binary search on starts
			int lo = 0, hi = (int)elems.size() - 1, cand = -1;
			while (lo <= hi) {
				int mid = (lo + hi) / 2;
				if (elems[mid].start <= addr) { cand = mid; lo = mid + 1; }
				else hi = mid - 1;
			}
			if (cand >= 0) {
				const Elem& e = elems[cand];
				int64 rel = addr - e.start;
				if (rel < types[e.type].size) {
					// descend
					string path = e.name;
					int tid = e.type;
					bool ok = true;
					while (!types[tid].memberName.empty()) {
						const TypeInfo& t = types[tid];
						// binary search member with largest offset <= rel
						int l = 0, r = (int)t.memberOff.size() - 1, mi = -1;
						while (l <= r) {
							int mid = (l + r) / 2;
							if (t.memberOff[mid] <= rel) { mi = mid; l = mid + 1; }
							else r = mid - 1;
						}
						if (mi < 0) { ok = false; break; }
						int mtid = typeId[t.memberType[mi]];
						if (rel >= t.memberOff[mi] + types[mtid].size) { ok = false; break; }
						rel -= t.memberOff[mi];
						path += "." + t.memberName[mi];
						tid = mtid;
					}
					if (ok) answer = path;
				}
			}
			cout << answer << "\n";
		}
	}
	return 0;
}
