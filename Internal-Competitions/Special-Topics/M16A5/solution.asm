# M16A5 MIPS S163 Checker: a sequence is S163 iff no i<j<k has
# a[i] + a[k] == 2*a[j] (no 3-term arithmetic subsequence).
    .data
arr:    .space 400         # N <= 100 ints
acc:    .asciiz "Accepted"
wa:     .asciiz "Wrong Answer"
    .text
    .globl main
main:
    li $v0, 5
    syscall
    move $s0, $v0          # N
    move $t0, $zero
read_loop:
    beq $t0, $s0, check
    li $v0, 5
    syscall
    sll $t1, $t0, 2
    sw $v0, arr($t1)
    addi $t0, $t0, 1
    j read_loop
check:
    move $t0, $zero        # i
i_loop:
    addi $t1, $t0, 1
    bge $t1, $s0, ok       # no j left -> done
    move $t1, $t1          # j = i+1 (already in $t1)
j_loop:
    addi $t2, $t1, 1
    bge $t2, $s0, next_i
k_loop:
    bge $t2, $s0, next_j
    sll $t3, $t0, 2
    lw $t4, arr($t3)       # a[i]
    sll $t3, $t2, 2
    lw $t5, arr($t3)       # a[k]
    add $t4, $t4, $t5      # a[i] + a[k]
    sll $t3, $t1, 2
    lw $t5, arr($t3)       # a[j]
    sll $t5, $t5, 1        # 2*a[j]
    beq $t4, $t5, bad
    addi $t2, $t2, 1
    j k_loop
next_j:
    addi $t1, $t1, 1
    j j_loop
next_i:
    addi $t0, $t0, 1
    j i_loop
ok:
    la $a0, acc
    li $v0, 4
    syscall
    j exit
bad:
    la $a0, wa
    li $v0, 4
    syscall
exit:
    li $v0, 10
    syscall
