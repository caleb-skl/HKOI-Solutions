# M16A3 MIPS Counting Sort: read N then N values in [0,100]; print sorted, one per line.
    .data
counts: .space 404         # 101 words
    .text
    .globl main
main:
    li $v0, 5
    syscall
    move $s0, $v0          # N
    move $t0, $zero        # i = 0
read_loop:
    beq $t0, $s0, output
    li $v0, 5
    syscall                # value v in $v0
    sll $t1, $v0, 2
    lw $t2, counts($t1)
    addi $t2, $t2, 1
    sw $t2, counts($t1)
    addi $t0, $t0, 1
    j read_loop
output:
    move $t0, $zero        # value v = 0..100
val_loop:
    bgt $t0, 100, done
    sll $t1, $t0, 2
    lw $t2, counts($t1)    # remaining count
rep_loop:
    beq $t2, $zero, next_val
    move $a0, $t0
    li $v0, 1
    syscall
    li $a0, 10
    li $v0, 11
    syscall
    addi $t2, $t2, -1
    j rep_loop
next_val:
    addi $t0, $t0, 1
    j val_loop
done:
    li $v0, 10
    syscall
