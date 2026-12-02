# M25E1 MIPS A+B or A-B?
# Reads A and B (one per line), prints (A + B) | (A - B)
# using the standard SPIM syscall convention.
        .text
        .globl main
main:
        li      $v0, 5          # read integer A
        syscall
        move    $t0, $v0
        li      $v0, 5          # read integer B
        syscall
        move    $t1, $v0
        add     $t2, $t0, $t1   # A + B
        sub     $t3, $t0, $t1   # A - B
        or      $t4, $t2, $t3   # (A + B) or (A - B), bitwise
        move    $a0, $t4
        li      $v0, 1          # print integer
        syscall
        li      $v0, 10         # exit
        syscall
