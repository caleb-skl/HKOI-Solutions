# M16A2 MIPS 12-Hour Time: read hour (24h) and minute; print "h:MM AM" / "h:MM PM".
    .data
colon:  .asciiz ":"
space:  .asciiz " "
am:     .asciiz "AM\n"
pm:     .asciiz "PM\n"
zero:   .asciiz "0"
    .text
    .globl main
main:
    li $v0, 5
    syscall
    move $t0, $v0          # hour 0..23
    li $v0, 5
    syscall
    move $t1, $v0          # minute 0..59
    # AM/PM: PM iff hour >= 12
    li $t2, 0              # 0 = AM, 1 = PM
    blt $t0, 12, conv
    li $t2, 1
conv:
    rem $t3, $t0, 12       # hour mod 12
    bne $t3, $zero, pr
    li $t3, 12             # 0 -> 12
pr:
    move $a0, $t3
    li $v0, 1
    syscall                # print hour (no leading zero)
    la $a0, colon
    li $v0, 4
    syscall
    bge $t1, 10, min2
    la $a0, zero
    li $v0, 4
    syscall                # leading zero for minute < 10
min2:
    move $a0, $t1
    li $v0, 1
    syscall                # print minute
    la $a0, space
    li $v0, 4
    syscall
    beq $t2, $zero, isam
    la $a0, pm
    j out
isam:
    la $a0, am
out:
    li $v0, 4
    syscall
    li $v0, 10
    syscall
