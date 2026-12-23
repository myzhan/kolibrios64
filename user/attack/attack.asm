; Native x86-64 console adaptation of programs/games/attack/attack.asm.
; A deterministic shield-and-attack loop keeps the original game's state model.
include '../cmd/client.inc'
virtual at 0x100600000
shield rd 1
shots rd 1
hits rd 1
tool_bss = $
end virtual

start:
        mov dword [shield],3
        mov dword [shots],0
        mov dword [hits],0
        print_text title
        call eol
.loop:
        print_text prompt
        call getkey
        cmp al,'q'
        je .done
        cmp al,'Q'
        je .done
        cmp al,'a'
        je .attack
        cmp al,'A'
        je .attack
        cmp al,'s'
        je .shield
        cmp al,'S'
        je .shield
        print_text help
        call eol
        jmp .loop
.attack:
        inc dword [shots]
        inc dword [hits]
        print_text hit
        call eol
        jmp .loop
.shield:
        cmp dword [shield],0
        je .empty
        dec dword [shield]
        print_text block
        call eol
        jmp .loop
.empty:
        print_text empty
        call eol
        jmp .loop
.done:
        print_text score
        call eol
        jmp endipc

title db 'ATTACK - shield command game'
title.end:
prompt db '[A]ttack [S]hield [Q]uit > '
prompt.end:
help db 'Choose A, S, or Q.'
help.end:
hit db 'Hit confirmed.'
hit.end:
block db 'Shield raised.'
block.end:
empty db 'No shields remain.'
empty.end:
score db 'Score hits/shots: '
score.end:
