import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    n = int(lines[0].strip())
    packets = {}
    for line in lines[1:]:
        if len(line) < 9:
            continue
        serial = int(line[3:5])
        code = int(line[5:9])
        payload = line[9:]
        if sum(ord(ch) for ch in payload) != code:
            continue  # transmission error: skip this packet
        if serial not in packets:
            packets[serial] = payload
        if len(packets) == n and all(s in packets for s in range(1, n + 1)):
            break
    sys.stdout.write("".join(packets.get(s, "") for s in range(1, n + 1)) + "\n")

main()
