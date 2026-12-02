# M16A1 MIPS Integer Division: read A, B; print A/B then A%B, each on its own line.
    .text
    .globl main
main:
    li $v0, 5
    syscall
    move $t0, $v0          # A
    li $v0, 5
    syscall
    move $t1, $v0          # B
    div $t0, $t1
    mflo $a0
    li $v0, 1
    syscall                # print quotient
    li $a0, 10
    li $v0, 11
    syscall                # newline
    mfhi $a0
    li $v0, 1
    syscall                # print remainder
    li $a0, 10
    li $v0, 11
    syscall                # newline
    li $v0, 10
    syscall
