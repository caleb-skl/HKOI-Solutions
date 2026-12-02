# M25E3 MIPS Fibonacci Sequence
# Reads N (1 <= N <= 40) and prints F_N with F_1 = F_2 = 1,
# using the standard SPIM syscall convention.
        .text
        .globl main
main:
        li      $v0, 5          # read N
        syscall
        move    $t0, $v0
        li      $t1, 1          # a = F_1
        li      $t2, 1          # b = F_2
        li      $t3, 3          # i = 3
loop:
        bgt     $t3, $t0, done
        add     $t4, $t1, $t2   # c = a + b
        move    $t1, $t2        # a = b
        move    $t2, $t4        # b = c
        addi    $t3, $t3, 1
        j       loop
done:
        move    $a0, $t2        # for N <= 2 this is still 1 = F_N
        li      $v0, 1          # print integer
        syscall
        li      $v0, 10         # exit
        syscall
