\ SPForth/meforth_samples/example.f, native window and speaker bindings.
DECIMAL
S" /sys/menuet.f" INCLUDED
VARIABLE emit_proc
: not_emit emit_proc DUP @ NOT SWAP ! ;
new_reg wnd_size
CREATE Music 0 ,

: my_wnd_resize wnd_size >regs 200 dx 50 si ;
: my_wnd
  my_wnd_resize $AABBCC sys_wnd
  $10DDEEFF $" ПРИМЕР ПРОГРАММЫ" COUNT 8 DUP sys_print
  Music C@ IF
    $10000000 $" Key: ?" DUP 6 + Music C@ SWAP C! COUNT 8 30 sys_print
  ELSE
    0 $" Нажмите любую клавишу" COUNT 8 30 sys_print
  THEN
  $6688DD 1 181 5 12 12 sys_button ;

: my_key
  K-KEY DUP 96 = IF not_emit DROP ELSE
    DUP Music C! 12 MOD 1+ $40 + 9 K-NOTE my_wnd
  THEN ;

: my_btn
  K-BTN ." Pressed button #" DUP . CR 1 = IF BYE THEN ;

CREATE handlers ' my_wnd , ' my_key , ' my_btn ,
VARIABLE hnd

: msg_loop_console ( subs -- )
  CR DUP hnd ! @EXECUTE
  0 emit_proc !
  BEGIN
    K-EVENT 1- CELLS hnd @ + @EXECUTE
    emit_proc @ IF
      WINDOW ." Console: backtick resumes, other keys return" CR
      KEY 96 = IF not_emit hnd @ @EXECUTE ELSE EXIT THEN
    THEN
  AGAIN ;

: new_me 0 Music ! handlers msg_loop_console ;
