; SPDX-License-Identifier: GPL-2.0-only
; fasm2 port of the flat 32-bit application interface in programs/macros.inc.
; The generated MENUET01 executables use the original int 40h ABI.

if ~ definite __kos_macros_loaded
__kos_macros_loaded = 1

include 'kglobals.inc'

; KolibriOS dll.obj uses absolute addresses. Each library descriptor
; points to a writable array of name pointers that the loader replaces
; with resolved entry points. Terminate each table with one zero DWORD.
macro library definitions*&
    iterate <lib*,filename*>, definitions
        dd __#lib#_library_table__, __#lib#_library_name__
    end iterate
    dd 0
    iterate <lib*,filename*>, definitions
        align 4
        __#lib#_library_name__ db filename, 0
    end iterate
end macro

macro import lib*, definitions*&
    align 4
    __#lib#_library_table__:
    iterate <entry*,external*>, definitions
        if used entry
            entry dd __#entry#_import_name__
        end if
    end iterate
    dd 0
    iterate <entry*,external*>, definitions
        if used entry
            align 4
            __#entry#_import_name__ db external, 0
        end if
    end iterate
end macro

macro export definitions*&
    iterate <entry*,external*>, definitions
        dd __#entry#_export_name__, entry
    end iterate
    dd 0
    iterate <entry*,external*>, definitions
        align 4
        __#entry#_export_name__ db external, 0
    end iterate
end macro

macro m2m dest*, src*
    push src
    pop dest
end macro

macro MEOS_APP_START?
    use32
    org 0
    db 'MENUET01'
    dd 1, __start, __end, __memory, __stack
    if used __params & ~ definite __params
        dd __params
    else
        dd 0
    end if
    dd 0
end macro

macro KOS_APP_START?
    MEOS_APP_START
end macro

macro CODE?
    __start:
end macro

macro DATA?
    __data:
    IncludeIGlobals
end macro

macro UDATA?
    if used __params & ~ definite __params
        __params db 0
        __end:
        rb 255
    else
        __end:
    end if
    __udata:
    IncludeUGlobals
end macro

macro MEOS_APP_END?
    align 32
    rb 2048
    __stack:
    __memory:
end macro

macro KOS_APP_END?
    MEOS_APP_END
end macro

; x86 registers are elements in fasm2. Check memory operands syntactically
; before testing for an absolute expression, including forward constants.
macro __kos_constant result*, value*
    match [addr], value
        result = 0
    else match size [addr], value
        result = 0
    else
        if value relativeto 0
            result = 1
        else
            result = 0
        end if
    end match
end macro

macro mpack dest*, upper*, lower*
    local up, lo
    __kos_constant up, upper
    __kos_constant lo, lower
    if up & lo
        mov dest, (upper) shl 16 + (lower)
    else
        if up
            mov dest, (upper) shl 16
        else
            mov dest, upper
            shl dest, 16
        end if
        add dest, lower
    end if
end macro

; An omitted operand preserves the register. Angle brackets strip one
; level of quoting, so <X,Y> passes two operands to __kos_mov.
macro __kos_mov dest*, upper, lower
    match , upper
    else match , lower
        mov dest, upper
    else
        mpack dest, upper, lower
    end match
end macro

macro mcall a,b,c,d,e,f,g
    __kos_mov eax,a
    __kos_mov ebx,b
    __kos_mov ecx,c
    __kos_mov edx,d
    __kos_mov esi,e
    __kos_mov edi,f
    __kos_mov ebp,g
    int 40h
end macro

; RECT declares named constants without reserving space.
struc RECT x*, y*, w*, h*
    .X = x
    .Y = y
    .W = w
    .H = h
end struc

include 'macro/struct.inc'

struct BOX
  left   dd ?
  top    dd ?
  width  dd ?
  height dd ?
ends

; Thread states:
TSTATE_RUNNING        = 0
TSTATE_RUN_SUSPENDED  = 1
TSTATE_WAIT_SUSPENDED = 2
TSTATE_ZOMBIE         = 3
TSTATE_TERMINATING    = 4
TSTATE_WAITING        = 5
TSTATE_FREE           = 9

; structures used in KolibriOS
struct process_information
  cpu_usage               dd ?  ; +0
  window_stack_position   dw ?  ; +4
  window_stack_value      dw ?  ; +6
                          dw ?  ; +8
  process_name            rb 12 ; +10
  memory_start            dd ?  ; +22
  used_memory             dd ?  ; +26
  PID                     dd ?  ; +30
  box                     BOX   ; +34
  slot_state              dw ?  ; +50   TSTATE_*
                          dw ?  ; +52
  client_box              BOX   ; +54
  wnd_state               db ?  ; +70
  event_mask              dd ?  ; +71
  keyboard_mode           db ?  ; +75
  rb (1024-76)
ends

struct system_colors
  frame            dd ? ;nonset1
  grab             dd ? ;nonset2
  work_dark        dd ?
  work_light       dd ?
  grab_text        dd ? ;window_title
  work             dd ?
  work_button      dd ?
  work_button_text dd ?
  work_text        dd ?
  work_graph       dd ?
ends

sizeof.BOX = sizeof BOX
sizeof.process_information = sizeof process_information
sizeof.system_colors = sizeof system_colors

; constants

; button flags
BT_DEL         = 0x80000000
BT_HIDE        = 0x40000000
BT_NOFRAME     = 0x20000000

; events
EV_IDLE        = 0
EV_TIMER       = 0
EV_REDRAW      = 1
EV_KEY         = 2
EV_BUTTON      = 3
EV_EXIT        = 4
EV_BACKGROUND  = 5
EV_MOUSE       = 6
EV_IPC         = 7
EV_STACK       = 8

; event mask bits for function 40
EVM_REDRAW     =          1b
EVM_KEY        =         10b
EVM_BUTTON     =        100b
EVM_EXIT       =       1000b
EVM_BACKGROUND =      10000b
EVM_MOUSE      =     100000b
EVM_IPC        =    1000000b
EVM_STACK      =   10000000b
EVM_DEBUG      =  100000000b
EVM_STACK2     = 1000000000b

EVM_MOUSE_FILTER  = 0x80000000
EVM_CURSOR_FILTER = 0x40000000

end if
