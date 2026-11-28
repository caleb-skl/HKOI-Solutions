import sys
from collections import deque

def beiju(line):
    front = []   # segments typed at Home, in reverse order of typing
    back = []
    cur = []
    at_home = False
    buf = []
    # simulate with a deque of chunks: text is built as chunks; '[' moves
    # the insertion point to the start, ']' to the end.
    chunks = deque()
    cur = []
    mode_end = True
    pieces = []
    # Simple model: maintain list of characters and a "home buffer".
    result = deque()
    home_buf = []
    typing_home = False
    cur_chunk = []
    def flush():
        nonlocal cur_chunk
        if cur_chunk:
            if typing_home:
                home_buf.append("".join(cur_chunk))
            else:
                result.append("".join(cur_chunk))
            cur_chunk = []
    for ch in line:
        if ch == "[":
            flush()
            typing_home = True
        elif ch == "]":
            flush()
            typing_home = False
        else:
            cur_chunk.append(ch)
    flush()
    return "".join(reversed(home_buf)) + "".join(result)

def main():
    out = []
    for ln in sys.stdin.read().split("\n"):
        if ln == "EOF":
            break
        if ln == "" :
            continue
        out.append(beiju(ln.rstrip("\r")))
    sys.stdout.write("\n".join(out))

main()
