include '/FASM/FASM2.INC'
define __k64_predefs __k64_predefs
__k64_predefs.available = 1

; Compare symbolic names in legacy FASM 1 conditions. Leave numeric
; expressions, register operations and unrelated conditions to fasm2.
calminstruction __k64_predefs.compare: &line&
    local id, token, stmt, key, expr, invert, items, rest
    match key =fix? token?, line
    jyes done
    match =if? expr, line
    jno next
    arrange stmt, =if
    jump parse
next:
    match =else? =if? expr, line
    jno ordinary
    arrange stmt, =else =if
parse:
    compute invert, 0
    match ~ (expr), expr
    jyes negative
    match ~ expr, expr
    jno positive
negative:
    compute invert, 1
positive:
    match (expr), expr
    match id:name =eq? token:name, expr, :
    jno list
    arrange items, token
    jump compare
list:
    match id:name =in? <items>, expr, :
    jno ordinary
compare:
    transform id, fix
    jyes literal
    arrange key, id
    transform key, __k64_predefs
    jyes defined_text
    ; An EQU alias for an unbound identifier represents a literal
    ; spelling. Aliases of numbers and defined labels are expressions.
    transform id
    jno ordinary
    match key:name, id, :
    jno ordinary
    check defined id
    jyes ordinary
    jump literal
defined_text:
    transform id
    jno ordinary
literal:
    match key:name, id, :
    jno ordinary
    stringify id
trim_id:
    check id shr (8 * (lengthof id - 1)) <= 32
    jno have_id
    compute id, string (id and (1 shl (8 * (lengthof id - 1)) - 1))
    jump trim_id
have_id:
    arrange items, items,
item:
    match token:name =, rest?, items, :
    jno ordinary
    transform token, fix
    match key:name, token, :
    jno ordinary
    stringify token
trim_token:
    check token shr (8 * (lengthof token - 1)) <= 32
    jno have_token
    compute token, string (token and (1 shl (8 * (lengthof token - 1)) - 1))
    jump trim_token
have_token:
    check token eq id
    jyes found
    arrange items, rest
    match , items
    jno item
    jump result
found:
    compute invert, 1 - invert
result:
    arrange line, stmt invert
    jump done
ordinary:
    transform line, fix
done:
    assemble line
end calminstruction

macro __k64_predefs.enable chain
    chain
    __k64_predefs.active = 1
    ; As in fasm2's fix.inc, line handlers are local to a source file.
    macro include?! file*, head
        include file, __k64_predefs.enable head
        purge ?, include?
    end macro
    calminstruction ?! &line&
        call __k64_predefs.compare, line
    end calminstruction
end macro

; fasm2's FIX installs a line handler on the first substitution. Use
; the same handler as -d so neither masks the other in nested includes.
macro fix?.enable? chain
    if ~ definite __k64_predefs.active
        __k64_predefs.enable chain
    end if
end macro
