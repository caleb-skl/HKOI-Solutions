# M25E4 MIPS A Symphony of Lights
# Reads N then N integers a_i (one per line). The lit set must
# always form one contiguous interval: the first building is
# free, every later one must extend the interval at an end.
# (A repeat can never extend the interval, so it fails too.)
# No array is kept - the interval [lo, hi] is the whole state,
# which also keeps the .data segment tiny.
# Standard SPIM syscalls.
        .data
s_maybe: .asciiz "Maybe"
s_fail:  .asciiz "Fail"

        .text
        .globl main
main:
        li      $v0, 5          # read N
        syscall
        move    $t0, $v0        # $t0 = N
        li      $t1, 0          # $t1 = k, number lit so far
        li      $t2, 0          # $t2 = lo
        li      $t3, 0          # $t3 = hi

loop:
        beq     $t1, $t0, maybe
        li      $v0, 5          # read a
        syscall
        move    $t4, $v0        # $t4 = a
        li      $t6, 1
        blt     $t4, $t6, fail  # a < 1
        bgt     $t4, $t0, fail  # a > N
        beqz    $t1, first
        addi    $t6, $t2, -1
        beq     $t4, $t6, extend_lo
        addi    $t6, $t3, 1
        beq     $t4, $t6, extend_hi
        j       fail
first:
        move    $t2, $t4
        move    $t3, $t4
        j       next
extend_lo:
        move    $t2, $t4
        j       next
extend_hi:
        move    $t3, $t4
next:
        addi    $t1, $t1, 1
        j       loop

maybe:
        la      $a0, s_maybe
        li      $v0, 4
        syscall
        li      $v0, 10
        syscall
fail:
        la      $a0, s_fail
        li      $v0, 4
        syscall
        li      $v0, 10
        syscall
