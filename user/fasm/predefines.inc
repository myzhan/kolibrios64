include '/FASM/FASM2.INC'
define __k64_predefs __k64_predefs

; FASM 1 compares identifier spellings in "if lang eq ru_RU". fasmg
; normally evaluates both sides as expressions. Only intercept this
; literal form for a command-line text definition or FIX alias, leaving
; numeric expressions and normal conditionals to the assembler.
macro __k64_predefs.enable chain
    chain
    __k64_predefs.active = 1
    ; As in fasm2's fix.inc, line handlers are local to a source file.
    macro include?! file*, head
        include file, __k64_predefs.enable head
        purge ?, include?
    end macro
    calminstruction ?! &line&
        local id, token, stmt, key
        match key =fix? token?, line
        jyes done
        match =if? id:name =eq? token:name, line, :
        jno next
        arrange stmt, =if
        jump compare
    next:
        match =else? =if? id:name =eq? token:name, line, :
        jno ordinary
        arrange stmt, =else =if
    compare:
        transform id, fix
        jyes literal
        arrange key, id
        transform key, __k64_predefs
        jno ordinary
        transform id
        jno ordinary
    literal:
        transform token, fix
        match key:name, token, :
        jno ordinary
        match key:name, id, :
        jno ordinary
        stringify token
        stringify id
        ; MATCH includes horizontal whitespace before the operator.
    trim:
        check id shr (8 * (lengthof id - 1)) <= 32
        jno ready
        compute id, string (id and (1 shl (8 * (lengthof id - 1)) - 1))
        jump trim
    ready:
        check token eq id
        jno inverse
        arrange line, stmt 1
        jump done
    inverse:
        arrange line, stmt 0
        jump done
    ordinary:
        transform line, fix
    done:
        assemble line
    end calminstruction
end macro

; fasm2's FIX installs a line handler on the first substitution. Use
; the same handler as -d so neither masks the other in nested includes.
macro fix?.enable? chain
    if ~ definite __k64_predefs.active
        __k64_predefs.enable chain
    end if
end macro
