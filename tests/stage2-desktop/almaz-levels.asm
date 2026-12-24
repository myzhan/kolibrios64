; Exercise the real level transition routines before opening the normal game.
include '../../user/almaz/almaz.asm'
store dword probe-APP_BASE at APP_BASE+12

probe:
        cld
        and rsp,-16
        lea rbp,[state]
        call reset_game
        mov dword [rbp+numer_level],8
        mov dword [rbp+gold],10
        mov dword [rbp+temp2],16
        call proverka_gold
        cmp dword [rbp+numer_level],8
        jne .fail
        inc dword [rbp+gold]
        call proverka_gold
        cmp dword [rbp+numer_level],9
        jne .fail
        lea rsi,[rbp+Dangeon2+9*256]
        lea rdi,[rbp+Dangeon]
        mov ecx,32
        repe cmpsq
        jne .fail
        mov dword [rbp+gold],9
        mov dword [rbp+temp2],16
        call proverka_gold
        cmp dword [rbp+numer_level],9
        jne .fail
        inc dword [rbp+gold]
        call proverka_gold
        cmp dword [rbp+hiro_lab],225
        jne .fail
        mov dword [rbp+hiro_lab],0
        lea rsi,[initial]
        mov rdi,rbp
        mov ecx,initial_end-initial
        repe cmpsb
        jne .fail
        ; A successful check opens the game with the normal first level.
        jmp start
.fail:
        jmp quit
