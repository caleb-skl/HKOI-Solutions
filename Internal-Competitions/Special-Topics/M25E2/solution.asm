# M25E2 MIPS Greeting Message
# Reads H, M and the username S (one per line) and prints
# "Good morning, S!" / "Good afternoon, S!" / "Good evening, S!"
# depending on the time of day, using SPIM syscalls.
        .data
s_morn: .asciiz "Good morning, "
s_aft:  .asciiz "Good afternoon, "
s_eve:  .asciiz "Good evening, "
s_bang: .asciiz "!"
name:   .space 24

        .text
        .globl main
main:
        li      $v0, 5          # read H
        syscall
        move    $t0, $v0
        li      $v0, 5          # read M (value not needed)
        syscall
        la      $a0, name       # read the username line
        li      $a1, 24
        li      $v0, 8
        syscall

        # strip a trailing newline left in the buffer by
        # the read-string syscall
        la      $t1, name
strip:
        lb      $t2, 0($t1)
        beq     $t2, 10, cut
        beqz    $t2, choose
        addi    $t1, $t1, 1
        j       strip
cut:
        sb      $zero, 0($t1)

choose:
        li      $t3, 4
        blt     $t0, $t3, is_evening    # H < 4
        li      $t3, 12
        blt     $t0, $t3, is_morning    # 4 <= H < 12
        li      $t3, 18
        blt     $t0, $t3, is_afternoon  # 12 <= H < 18
        j       is_evening              # H >= 18

is_morning:
        la      $a0, s_morn
        j       print
is_afternoon:
        la      $a0, s_aft
        j       print
is_evening:
        la      $a0, s_eve
print:
        li      $v0, 4          # print the greeting prefix
        syscall
        la      $a0, name       # print the username
        li      $v0, 4
        syscall
        la      $a0, s_bang     # print "!"
        li      $v0, 4
        syscall
        li      $v0, 10         # exit
        syscall
