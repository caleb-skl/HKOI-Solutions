# IOI 2021 "Robot" (HKOI version) — grader task.
# Implement find(n, m, grid) against the grader's movement functions.
# This reference version is written with the four movement functions
# passed in as callables so it can be tested with a simulated grader:
#     find(n, m, grid, up, down, left, right)
# On the judge, bind up/down/left/right to the grader's functions.
#
# Strategy: depth-first exploration. The robot learns the maze purely
# from the return values of the movement calls (the statement says the
# robot does not know the wall locations). It visits every reachable
# empty cell exactly once as a "new" cell and returns to (0, 0).

def find(n, m, grid, up, down, left, right):
    moves = {"U": up, "D": down, "L": left, "R": right}
    delta = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}
    opposite = {"U": "D", "D": "U", "L": "R", "R": "L"}
    visited = {(0, 0)}
    # iterative DFS; each stack frame: [row, col, list of dirs to try]
    stack = [[0, 0, ["U", "D", "L", "R"]]]
    while stack:
        r, c, todo = stack[-1]
        if not todo:
            stack.pop()
            if stack:
                # move back to the parent cell
                pr, pc = stack[-1][0], stack[-1][1]
                for d, (dr, dc) in delta.items():
                    if (r + dr, c + dc) == (pr, pc):
                        moves[d]()
                        break
            continue
        d = todo.pop()
        dr, dc = delta[d]
        nr, nc = r + dr, c + dc
        if not (0 <= nr < n and 0 <= nc < m):
            continue
        if (nr, nc) in visited:
            continue
        if moves[d]():
            visited.add((nr, nc))
            stack.append([nr, nc, ["U", "D", "L", "R"]])
    # the DFS backtracking leaves the robot at (0, 0)
