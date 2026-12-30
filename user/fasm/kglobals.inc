; SPDX-License-Identifier: GPL-2.0-only
; fasm2 implementation of programs/kglobals.inc and programs/macros.inc
; Copyright (C) KolibriOS team 2004-2015

if ~ definite __kos_globals_loaded
__kos_globals_loaded = 1

; A fasm2 structure installs its own line handler and blocks replayed by
; CALM bypass the source line handler. Recognize the same FASM 1 symbol
; comparisons there, including EQU aliases and IN lists.
if definite __k64_predefs.available
    iterate keyword, if, else
        calminstruction keyword?! &expr&
            local line
            arrange line, =keyword expr
            call __k64_predefs.compare, line
        end calminstruction
    end iterate
end if

__kos_collecting = 0

; FASM 1 stacks successive definitions of a block macro. The last block
; appears first in the image, but the lines within each block retain
; their original order. Keep two independent pairs of CALM stacks.
iterate <start,collector>, iglobal,__kos_initialized, uglobal,__kos_uninitialized
    calminstruction collector: &line&
        local pending, blocks
        match =__kos_flush, line
        jyes replay
        match =endg?, line
        jyes close
        match =endg_nested?, line
        jyes close
        match =__kos_check_endg, line
        jyes missing
        match =iglobal?, line
        jyes nested
        match =uglobal?, line
        jyes nested
        take pending, line
        exit
      missing:
        err 'missing endg for global block'
        exit
      nested:
        err 'nested global block'
        exit
      close:
        take blocks, pending
        jyes close
        compute __kos_collecting, 0
        asm purge ?
        exit
      replay:
        take line, blocks
        jno done
        assemble line
        jump replay
      done:
    end calminstruction

    macro start?
        __kos_collecting = 1
        calminstruction ?! &text&
            call collector, text
        end calminstruction
    end macro

    calminstruction collector#_flush
        xcall collector, <__kos_flush>
    end calminstruction

    macro start#_nested?
        start
    end macro
end iterate

macro IncludeIGlobals?
    __kos_initialized_flush
end macro

macro IncludeUGlobals?
    local first, bytes
    first = $
    virtual at $
        __kos_uninitialized_flush
        bytes = $ - first
    end virtual
    rb bytes
end macro

macro IncludeAllGlobals?
    IncludeIGlobals
    IncludeUGlobals
end macro

macro __kos_check_endg
    if __kos_collecting
        err 'missing endg for global block'
    end if
end macro
postpone
    __kos_check_endg
end postpone

end if
