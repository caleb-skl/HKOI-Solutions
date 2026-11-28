import sys
import heapq

def main():
    lines = sys.stdin.read().split("\n")
    segments = []
    i = 0
    while i < len(lines) and lines[i].strip() != "":
        parts = lines[i].split(",")
        a, b, route, miles = parts[0], parts[1], parts[2], int(parts[3])
        segments.append((a, b, route, miles))
        i += 1
    i += 1  # skip the empty line
    queries = []
    while i < len(lines):
        if lines[i].strip() != "":
            a, b = lines[i].split(",")
            queries.append((a, b))
        i += 1
    adj = {}
    for a, b, route, miles in segments:
        adj.setdefault(a, []).append((b, route, miles))
        adj.setdefault(b, []).append((a, route, miles))

    def best_path(src, dst):
        # key: (miles, segments, city-name sequence, route-name sequence)
        start_key = (0, 0, (src,), ())
        best = {src: start_key}
        prev = {}
        pq = [(start_key, src)]
        while pq:
            key, u = heapq.heappop(pq)
            if key != best.get(u):
                continue
            if u == dst:
                break
            miles, segs, cities, routes = key
            for v, route, w in adj.get(u, []):
                nk = (miles + w, segs + 1, cities + (v,), routes + (route,))
                if v not in best or nk < best[v]:
                    best[v] = nk
                    prev[v] = (u, route, w)
                    heapq.heappush(pq, (nk, v))
        # reconstruct segments
        path = []
        node = dst
        while node != src:
            u, route, w = prev[node]
            path.append((u, node, route, w))
            node = u
        path.reverse()
        return path, best[dst][0]

    out = []
    for src, dst in queries:
        path, total = best_path(src, dst)
        out.append("")
        out.append("")
        out.append(f"{'From':<20} {'To':<20} {'Route':<10} {'Miles':<5}")
        out.append("-" * 20 + " " + "-" * 20 + " " + "-" * 10 + " " + "-" * 5)
        for a, b, route, w in path:
            out.append(f"{a:<20} {b:<20} {route:<10} {w:>5}")
        out.append(" " * 53 + "-" * 5)
        out.append(f"{'':<20} {'Total':>20} {'':<10} {total:>5}")
    sys.stdout.write("\n".join(out))

main()
