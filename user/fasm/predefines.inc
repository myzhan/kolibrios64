; FASM 1 compares identifier spellings in "if lang eq ru_RU". fasmg
; normally evaluates both sides as expressions. Only intercept this
; literal form for a command-line text definition, leaving all numeric
; expressions and normal conditionals to the assembler.
macro __k64_predefs.enable chain
    chain
    ; As in fasm2's fix.inc, line handlers are local to a source file.
    macro include?! file*, head
        include file, __k64_predefs.enable head
        purge ?, include?
    end macro
    calminstruction ?! &line&
        local id, token, stmt, key
        match =if? id:name =eq? token:name, line, :
        jno next
        arrange stmt, =if
        jump compare
    next:
        match =else? =if? id:name =eq? token:name, line, :
        jno done
        arrange stmt, =else =if
    compare:
        arrange key, id
        transform key, __k64_predefs
        jno done
        transform id
        jno done
        match key:name, id, :
        jno done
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
    done:
        assemble line
    end calminstruction
end macro
__k64_predefs.enable
