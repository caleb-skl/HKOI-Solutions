#include <string>

void append_F();
void append_L();
void append_R();
void append_J(std::string label);
void append_BB(std::string label);
void append_BW(std::string label);
void append_DIE();
void append_label(std::string label);

// T254 Robo's Recursive Realm.
// Program for the family: box on row 2, exit on the top edge (subtasks 1-2
// for R=0; the same program also handles the R=1 sample cases and the
// R=1 family cases whose recur direction never blocks a needed push --
// see README). Robo starts at (1,1) facing DOWN. Directions are the
// grader's: UP=0, RIGHT=1, DOWN=2, LEFT=3 (clockwise); L: d->d+3, R: d->d+1.
// The program never counts: the exit column is re-located by BW tests
// (the exit cell is the only non-wall cell outside the border), and after
// every single box push a detour re-tests whether the box is in the
// exit column. BB is checked before every F that could touch the box,
// so the box is only ever moved by deliberate pushes.

void construct_instructions(int R, int N) {
    (void)R; (void)N; // the program is uniform in R and N

    // ---- FIND_EXIT: sweep row 1 facing UP; BW is false exactly at the
    // exit column. Entry: (1,1) facing DOWN. Exit: (1,cE) facing UP.
    append_L(); append_L();                       // DOWN -> RIGHT -> UP
    append_label("fx_test");                      // (1,c) facing UP
    append_BW("fx_step");                         // wall ahead -> step right
    append_J("fx_found");                         // no wall -> exit column
    append_label("fx_step");
    append_R(); append_F(); append_L();           // -> (1,c+1) facing UP
    append_J("fx_test");
    append_label("fx_found");                     // (1,cE) facing UP

    // ---- CHECK_ALIGN: is the box at (2,cE), directly below the exit?
    append_L(); append_L();                       // UP -> LEFT -> DOWN
    append_BB("al_goaround");                     // box at (2,cE)
    append_F();                                   // -> (2,cE) facing DOWN
    append_J("box_hunt");
    append_label("al_goaround");                  // (1,cE) DOWN, box (2,cE)
    append_L(); append_F();                       // -> (1,cE+1) facing RIGHT
    append_R(); append_F(); append_F();           // -> (3,cE+1) facing DOWN
    append_R(); append_F();                       // -> (3,cE) facing LEFT
    append_R();                                   // LEFT -> UP
    append_J("final_push");
    append_label("box_hunt");                     // (2,cE) facing DOWN

    // ---- BOX_HUNT: walk left along row 2 (BB-checked: bumping into the
    // box from its right means cB < cE, i.e. push-right mode), then sweep
    // right from (2,1) to find the box.
    append_R();                                   // DOWN -> LEFT
    append_label("bh_left");                      // (2,c) facing LEFT
    append_BW("bh_turn");                         // wall -> at (2,1)
    append_BB("bh_hitL");                         // box ahead -> cB < cE
    append_F();
    append_J("bh_left");
    append_label("bh_hitL");                      // (2,cB+1) LEFT, box (2,cB)
    append_L(); append_F();                       // -> (3,cB+1) facing DOWN
    append_R(); append_F(); append_F();           // -> (3,cB-1) facing LEFT
    append_R(); append_F();                       // -> (2,cB-1) facing UP
    append_R();                                   // UP -> RIGHT
    append_J("pr_loop");
    append_label("bh_turn");                      // (2,1) facing LEFT
    append_L(); append_L();                       // LEFT -> DOWN -> RIGHT
    append_label("bh_sweep");                     // (2,c) facing RIGHT
    append_BB("bh_found");
    append_F();
    append_J("bh_sweep");
    append_label("bh_found");                     // (2,cB-1) RIGHT, box (2,cB)

    // ---- EQ_TEST: detour above the box and BW-test its column.
    // Entry: (2,cB-1) facing RIGHT, box at (2,cB).
    append_L(); append_F();                       // -> (1,cB-1) facing UP
    append_R(); append_F();                       // -> (1,cB) facing RIGHT
    append_L();                                   // RIGHT -> UP
    append_BW("eq_no");                           // wall -> not aligned
    append_J("fin_from_top");                     // exit above box: aligned
    append_label("eq_no");                        // (1,cB) facing UP
    append_L(); append_F();                       // -> (1,cB-1) facing LEFT
    append_L(); append_F();                       // -> (2,cB-1) facing DOWN
    append_L();                                   // DOWN -> RIGHT (entry cfg)

    // ---- DIR_TEST: walk left along row 1 from column cB-1, BW-testing
    // each column. Finding the exit means cE < cB (push-left mode);
    // reaching (1,1) with wall everywhere means cE > cB (push-right).
    append_L(); append_F();                       // -> (1,cB-1) facing UP
    append_label("dt_test");                      // (1,c) facing UP
    append_BW("dt_step");                         // wall -> step left
    append_J("pl_setup");                         // exit found: cE = c < cB
    append_label("dt_step");
    append_L();                                   // UP -> LEFT
    append_BW("pr_setup");                        // wall ahead -> at (1,1)
    append_F();                                   // -> (1,c-1)
    append_R();                                   // LEFT -> UP
    append_J("dt_test");
    append_label("pl_setup");                     // (1,cE) facing UP, cE < cB
    append_L(); append_L();                       // UP -> LEFT -> DOWN
    append_F();                                   // -> (2,cE)
    append_L();                                   // DOWN -> RIGHT
    append_label("pl_sweep");                     // (2,c) facing RIGHT
    append_BB("pl_around");
    append_F();
    append_J("pl_sweep");
    append_label("pl_around");                    // (2,cB-1) RIGHT, box (2,cB)
    append_R(); append_F();                       // -> (3,cB-1) facing DOWN
    append_L(); append_F(); append_F();           // -> (3,cB+1) facing RIGHT
    append_L(); append_F();                       // -> (2,cB+1) facing UP
    append_L();                                   // UP -> LEFT

    // ---- PUSH_LEFT loop. Entry: (2,c+1) facing LEFT, box at (2,c).
    // Push once, detour above the new box position, BW-test its column;
    // repeat until the box is in the exit column.
    append_label("pl_loop");
    append_F();                                   // box -> (2,c-1); Robo (2,c)
    append_R(); append_F();                       // -> (1,c) facing UP
    append_L(); append_F();                       // -> (1,c-1) facing LEFT
    append_R();                                   // LEFT -> UP
    append_BW("pl_ret");                          // wall -> keep pushing
    append_J("fin_from_topL");                    // box in exit column
    append_label("pl_ret");                       // (1,c-1) facing UP
    append_R(); append_F();                       // -> (1,c) facing RIGHT
    append_R(); append_F();                       // -> (2,c) facing DOWN
    append_R();                                   // DOWN -> LEFT (loop cfg)
    append_J("pl_loop");
    append_label("fin_from_topL");                // (1,c-1) UP, box (2,c-1)
    append_R(); append_F();                       // -> (1,c) facing RIGHT
    append_R(); append_F(); append_F();           // -> (3,c) facing DOWN
    append_R(); append_F();                       // -> (3,c-1) facing LEFT
    append_R();                                   // LEFT -> UP
    append_J("final_push");

    // ---- pr_setup: entered at (1,1) facing LEFT when DIR_TEST found no
    // exit at or left of the box (so cE > cB). Sweep row 2 rightwards.
    append_label("pr_setup");
    append_L(); append_F();                       // -> (2,1) facing DOWN
    append_L();                                   // DOWN -> RIGHT
    append_label("pr_sweep");                     // (2,c) facing RIGHT
    append_BB("pr_loop");
    append_F();
    append_J("pr_sweep");

    // ---- PUSH_RIGHT loop. Entry: (2,c-1) facing RIGHT, box at (2,c).
    append_label("pr_loop");
    append_F();                                   // box -> (2,c+1); Robo (2,c)
    append_L(); append_F();                       // -> (1,c) facing UP
    append_R(); append_F();                       // -> (1,c+1) facing RIGHT
    append_L();                                   // RIGHT -> UP
    append_BW("pr_ret");                          // wall -> keep pushing
    append_J("fin_from_topR");                    // box in exit column
    append_label("pr_ret");                       // (1,c+1) facing UP
    append_L(); append_F();                       // -> (1,c) facing LEFT
    append_L(); append_F();                       // -> (2,c) facing DOWN
    append_L();                                   // DOWN -> RIGHT (loop cfg)
    append_J("pr_loop");
    append_label("fin_from_topR");                // (1,c+1) UP, box (2,c+1)
    append_L(); append_F();                       // -> (1,c) facing LEFT
    append_L(); append_F(); append_F();           // -> (3,c) facing DOWN
    append_L(); append_F();                       // -> (3,c+1) facing RIGHT
    append_L();                                   // RIGHT -> UP
    append_J("final_push");

    // ---- fin_from_top: EQ_TEST found the box already in the exit column.
    // Entry: (1,cB) facing UP, box at (2,cB). Walk around below the box.
    append_label("fin_from_top");
    append_R(); append_F();                       // -> (1,cB+1) facing RIGHT
    append_R(); append_F(); append_F();           // -> (3,cB+1) facing DOWN
    append_R(); append_F();                       // -> (3,cB) facing LEFT
    append_R();                                   // LEFT -> UP
    append_J("final_push");

    // ---- final_push. Entry: (3,k) facing UP, box at (2,k), exit (0,k).
    // Push once; the box must now be directly ahead at (1,k). If it is
    // not, the push teleported Robo instead (R=1 with recur direction
    // UP): the box can never move up, the top exit is unreachable, and
    // DIE is correct. In R=0 the BB test always succeeds.
    append_label("final_push");
    append_F();                                   // box -> (1,k); Robo (2,k)
    append_BB("fp_push2");
    append_DIE();
    append_label("fp_push2");
    append_F();                                   // box -> (0,k) = exit
    append_label("end");
}
