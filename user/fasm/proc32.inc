; SPDX-License-Identifier: GPL-2.0-only
; Procedure declarations and prologues come from the fasm2 SDK.
; KolibriOS programs/proc32.inc passes one DWORD per argument, even
; when the operand is a quoted immediate. The Windows SDK's automatic
; string and double handling would change the argument layout.

if ~ definite __kos_proc32_loaded
__kos_proc32_loaded = 1

include 'macro/proc32.inc'

; FASM 1 accepts "proc name, arg" and "proc name uses reg, arg".
; Give each body a simple private name, since fasm2's nested parameter
; namespaces do not resolve correctly for qualified names like dll.Load.
mvmacro __kos_proc, proc?
macro __kos_body body*, name*, args&
    if used name
        name:
        assert name = body
    end if
    __kos_proc body args
end macro

calminstruction proc? &statement&
    local name, args, index
    init index
    compute index, index+1
    match name:name args?, statement, :
    jno bad
    match =, args, args
    arrange statement, =__kos_body =__kos_procedure#index, name, args
    assemble statement
    exit
  bad:
    err 'missing procedure name'
end calminstruction

macro __kos_call target*, caller_pops*, args&
    local count
    count = 0
    iterate argument, args
        indx %% - % + 1
        pushd argument
        count = count + 1
    end iterate
    call target
    if caller_pops & (count > 0)
        add esp, count*4
    end if
end macro

macro stdcall target*, args&
    __kos_call target, 0, args
end macro

macro ccall target*, args&
    __kos_call target, 1, args
end macro

; The fasm2 invoke and cinvoke macros forward to stdcall and ccall.

end if
