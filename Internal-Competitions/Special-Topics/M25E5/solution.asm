# M25E5 MIPS Kowloon Walled City
# Reads N M, then M pathways U_i V_i (one integer per line),
# then K and the walk S_1..S_K. Prints "Valid" iff every step
# uses a pathway, no pathway is used twice, and at the final
# node no unused pathway is incident to it.
# Standard SPIM syscalls.
        .data
U:      .space 112              # 28 words
V:      .space 112
USED:   .space 112
s_valid:   .asciiz "Valid"
s_invalid: .asciiz "Invalid"

        .text
        .globl main
main:
        li      $v0, 5          # read N (not needed further)
        syscall
        li      $v0, 5          # read M
        syscall
        move    $s1, $v0        # $s1 = M
        la      $s3, U
        la      $s4, V
        la      $s5, USED
        li      $t0, 0          # i = 0
read_edges:
        beq     $t0, $s1, read_k
        li      $v0, 5          # read U_i
        syscall
        move    $t1, $t0
        sll     $t1, $t1, 2
        add     $t2, $s3, $t1
        sw      $v0, 0($t2)
        li      $v0, 5          # read V_i
        syscall
        add     $t2, $s4, $t1
        sw      $v0, 0($t2)
        addi    $t0, $t0, 1
        j       read_edges

read_k:
        li      $v0, 5          # read K
        syscall
        move    $s2, $v0        # $s2 = K
        li      $v0, 5          # read S_1
        syscall
        move    $s0, $v0        # $s0 = previous node
        li      $t0, 1          # steps done = 1

walk:
        beq     $t0, $s2, final_check
        li      $v0, 5          # read next node
        syscall
        move    $t3, $v0        # $t3 = next
        # find an unused edge {prev, next}
        li      $t1, 0          # j = 0
find:
        beq     $t1, $s1, invalid
        sll     $t2, $t1, 2
        add     $t4, $s5, $t2
        lw      $t5, 0($t4)
        bnez    $t5, find_next  # already used
        add     $t6, $s3, $t2
        lw      $t7, 0($t6)     # U_j
        add     $t6, $s4, $t2
        lw      $t8, 0($t6)     # V_j
        beq     $t7, $s0, check_v
        beq     $t7, $t3, check_v2
        j       find_next
check_v:                        # U_j == prev: need V_j == next
        beq     $t8, $t3, use_edge
        j       find_next
check_v2:                       # U_j == next: need V_j == prev
        beq     $t8, $s0, use_edge
        j       find_next
use_edge:
        li      $t5, 1
        sw      $t5, 0($t4)     # mark used
        move    $s0, $t3        # prev = next
        addi    $t0, $t0, 1
        j       walk
find_next:
        addi    $t1, $t1, 1
        j       find

final_check:
        li      $t1, 0          # j = 0
fc_loop:
        beq     $t1, $s1, valid
        sll     $t2, $t1, 2
        add     $t4, $s5, $t2
        lw      $t5, 0($t4)
        bnez    $t5, fc_next    # used edges are fine
        add     $t6, $s3, $t2
        lw      $t7, 0($t6)     # U_j
        beq     $t7, $s0, invalid   # unused edge incident to final node
        add     $t6, $s4, $t2
        lw      $t7, 0($t6)     # V_j
        beq     $t7, $s0, invalid
fc_next:
        addi    $t1, $t1, 1
        j       fc_loop

valid:
        la      $a0, s_valid
        li      $v0, 4
        syscall
        li      $v0, 10
        syscall
invalid:
        la      $a0, s_invalid
        li      $v0, 4
        syscall
        li      $v0, 10
        syscall
