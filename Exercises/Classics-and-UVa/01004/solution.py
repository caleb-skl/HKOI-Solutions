import sys
import re

CHARS = " ABCDEFGHIJKLMNOPQRSTUVWXYZ"

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    identity = list(map(int, lines[0].split()))
    # number of each character, and the character for each number
    num_of = {CHARS[i]: identity[i] for i in range(27)}
    char_of = {identity[i]: CHARS[i] for i in range(27)}
    out = []
    for line in lines[1:]:
        if not line.strip():
            continue
        # The key is the final integer on the line. The message may itself
        # end in spaces, so split at the LAST single whitespace before the
        # trailing digits (a greedy match), not at a whitespace run.
        mm = re.match(r"^(.*)\s(\d+)\s*$", line)
        if not mm:
            continue
        msg, key_s = mm.group(1), mm.group(2)
        key = int(key_s)
        plain = "".join(char_of[(num_of[ch] - key) % 27] for ch in msg)
        out.append(f"[{plain}]")
    sys.stdout.write("\n".join(out))

main()
