# M16A4 MIPS Postfix Calculator: read chars (syscall 12); digits 0-9 are
# operands, '+', '-', '*' are binary operators; the expression is valid.
# Values are kept on the hardware stack. Any other character (newline,
# EOF marker) ends the input; the single remaining value is the result.
    .text
    .globl main
main:
read_loop:
    li $v0, 12
    syscall                # $v0 = next character
    move $t0, $v0
    blt $t0, 48, not_digit # '0' = 48
    bgt $t0, 57, not_digit # '9' = 57
    addi $t0, $t0, -48
    addi $sp, $sp, -4
    sw $t0, 0($sp)
    j read_loop
not_digit:
    beq $t0, 43, do_add    # '+'
    beq $t0, 45, do_sub    # '-'
    beq $t0, 42, do_mul    # '*'
    j finish               # anything else: end of expression
do_add:
    lw $t1, 0($sp)
    lw $t2, 4($sp)
    add $t1, $t2, $t1
    addi $sp, $sp, 4
    sw $t1, 0($sp)
    j read_loop
do_sub:
    lw $t1, 0($sp)         # b (top)
    lw $t2, 4($sp)         # a
    sub $t1, $t2, $t1      # a - b
    addi $sp, $sp, 4
    sw $t1, 0($sp)
    j read_loop
do_mul:
    lw $t1, 0($sp)
    lw $t2, 4($sp)
    mul $t1, $t2, $t1
    addi $sp, $sp, 4
    sw $t1, 0($sp)
    j read_loop
finish:
    lw $a0, 0($sp)
    li $v0, 1
    syscall                # print result
    li $a0, 10
    li $v0, 11
    syscall
    li $v0, 10
    syscall
