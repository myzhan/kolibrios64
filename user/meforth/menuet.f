\ Port of SPForth/meforth_samples/menuet.f.
S" /sys/locals.f" INCLUDED

VARIABLE reg_struc
: >regs reg_struc ! ;
: new_reg CREATE HERE >regs 6 CELLS ALLOT ;
: ax reg_struc @ ! ;
: bx reg_struc @ 1 CELLS + ! ;
: cx reg_struc @ 2 CELLS + ! ;
: dx reg_struc @ 3 CELLS + ! ;
: si reg_struc @ 4 CELLS + ! ;
: di reg_struc @ 5 CELLS + ! ;
: << ( x y -- packed ) SWAP 16 LSHIFT + ;

\ Pass bounded Forth addresses and cells through typed native words.
: sys_print ( color addr len x y -- ) K-PRINT ;
: sys_button ( color id x y width height -- ) K-BUTTON ;
: sys_wnd ( background -- ) reg_struc @ 3 CELLS + DUP @ SWAP CELL+ @ K-WND ;
: @EXECUTE @ EXECUTE ;
