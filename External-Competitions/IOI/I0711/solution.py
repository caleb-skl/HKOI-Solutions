# IOI 2007 "Aliens" (grader task).
# find_center(N, X0, Y0, examine, solution): the meadow holds
# a 5x5 chessboard of M x M blocks (M odd, >= 3); the 13 red
# squares of the shield pattern (block coordinates with even
# sum, corners and centre included) are flattened. (X0, Y0)
# is one flattened cell. Find the centre cell of the central
# block using at most 300 examine() calls.
#
# Method: the flattened run through (X0, Y0) along its row
# has length exactly M (neighbouring blocks in the row are
# white), and its ends are found by exponential + binary
# search (the pattern within the search bracket is monotone:
# block cells, then the white block / outside). Probing the
# centres of the blocks two steps away in the same row (and
# four steps, if needed) identifies which block column of
# the five contains X0; the same vertically. The centre then
# follows from the block size and indices.

def find_center(N, X0, Y0, examine, solution):
    def ex(x, y):
        if 1 <= x <= N and 1 <= y <= N:
            return examine(x, y)
        return 0

    def first_zero_dist(x, y, dx, dy):
        # smallest d >= 1 with ex(x + dx*d, y + dy*d) == 0
        prev = 0
        d = 1
        while ex(x + dx * d, y + dy * d) == 1:
            prev = d
            d *= 2
        lo, hi = prev, d  # zero lies in (prev, hi]
        while hi - lo > 1:
            mid = (lo + hi) // 2
            if ex(x + dx * mid, y + dy * mid) == 1:
                lo = mid
            else:
                hi = mid
        return hi

    dl = first_zero_dist(X0, Y0, -1, 0)
    dr = first_zero_dist(X0, Y0, 1, 0)
    left = X0 - dl + 1
    right = X0 + dr - 1
    M = right - left + 1
    mid = (M - 1) // 2
    bcx = left + mid  # centre x of the block containing X0

    def block_index(center_along, fixed, horizontal):
        def probe(off):
            if horizontal:
                return ex(center_along + off * M, fixed)
            return ex(fixed, center_along + off * M)
        l2 = probe(-2)
        r2 = probe(2)
        if l2 and r2:
            return 3
        if r2:
            return 1 if probe(4) else 2
        return 5 if probe(-4) else 4

    c0 = block_index(bcx, Y0, True)
    db = first_zero_dist(X0, Y0, 0, -1)
    dt = first_zero_dist(X0, Y0, 0, 1)
    bottom = Y0 - db + 1
    bcy = bottom + mid
    r0 = block_index(bcy, X0, False)
    cx = bcx + (3 - c0) * M
    cy = bcy + (3 - r0) * M
    solution(cx, cy)
