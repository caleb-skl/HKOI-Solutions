# 01007 — Packet Re-assembly

Source: https://judge.hkoi.org/task/01007 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A file is broken into packets. Each packet line begins with a 3-digit destination address, a 2-digit packet serial number and a 4-digit error-checking code; the rest of the line is the packet's payload. The error-checking code is the sum of the ASCII codes of all the payload characters. A packet whose code does not match its payload has a transmission error and is skipped; a correct retransmission arrives later. After all the packets have arrived without error, re-assemble the file (in serial-number order) and display it.

## Input

The first line is an integer: the number of packets there would be if there were no error. Each following line is one packet, in the format above. Input continues until every packet has arrived correctly.

## Output

Output the re-assembled file: the payloads of packets 1 to N concatenated in serial-number order.

## Samples

Sample 1 input:
```
3
888020244s a
888030480 tst
888010545This i
888030480 tet
888030480 test
```
Sample 1 output:
```
This is a test
```

## Constraints

No constraints are stated on the page. (Credits: Chan Siu Man, 2003-02-22.)

## Notes

In the sample, the first two copies of packet 03 fail the checksum (payloads ` tst` and ` tet` sum to 379 and 365, not 480) and are skipped; the third copy (` test`, 480) completes the file. Payloads may begin with a space, so lines must not be stripped. The destination address plays no part in the re-assembly.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
