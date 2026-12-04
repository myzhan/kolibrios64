; Theme colour slots retain their original INI names. Defaults allow the
; original standard appearance even if a preferences file is unavailable.
C_BACK=0
C_GRID=1
C_BODY=2
C_HEAD=3
C_LIVES=4
C_LOGO=5
C_VERSION=6
C_PAUSE=7
C_OVER=8
C_WIN=9
C_NAV=10
C_END_TEXT=11
C_END_SCORE=12
C_FOOD=13
C_SCORE=14
C_SCORE_LABEL=15
C_LEVEL=16
C_LEVEL_LABEL=17
C_BEST=18
C_BEST_LABEL=19
C_CHAMP_LABEL=20
C_CHAMP=21
C_BUTTON=22
C_BUTTON_TEXT=23
C_STONE=24
C_SPLASH=25
C_SPLASH_LABEL=26
C_SPLASH_NUMBER=27
COLOR_COUNT=28
load_preferences:
        lea     rdi,[palette]
        lea     rsi,[defaults]
        mov     ecx,COLOR_COUNT
        rep movsd
        mov     dword [decorations],3
        mov     dword [cell],20
        mov     dword [best],777
        mov     dword [best+4],222
        mov     dword [base_period],21
        mov     byte [lives_style],2
        mov     byte [level_titles],1
        mov     byte [separator],'/'
        lea     rdi,[keys]
        lea     rsi,[default_keys]
        mov     ecx,7
        rep movsb
        lea     rdi,[user_ini]
        call    read_ini
        test    rax,rax
        jns     .loaded
        lea     rdi,[stock_ini]
        call    read_ini
        test    rax,rax
        js      .speed
.loaded:
        mov     [ini_len],eax
        lea     rsi,[prefs]
        lea     rdx,[speed_key]
        call    config_number
        jc      .smart
        cmp     eax,97
        ja      .smart
        mov     edx,101
        sub     edx,eax
        mov     [base_period],edx
.smart:
        lea     rsi,[prefs]
        lea     rdx,[smart_key]
        call    config_number
        jc      .lives
        test    eax,eax
        setnz   [smart_reverse]
.lives:
        lea     rsi,[prefs]
        lea     rdx,[lives_key]
        call    config_number
        jc      .titles
        and     eax,3
        mov     [lives_style],al
.titles:
        lea     rsi,[prefs]
        lea     rdx,[titles_key]
        call    config_number
        jc      .separator
        test    eax,eax
        setnz   [level_titles]
.separator:
        lea     rsi,[prefs]
        lea     rdx,[separator_key]
        call    config_value
        jc      .size
        test    ecx,ecx
        jz      .size
        mov     al,[rsi]
        mov     [separator],al
.size:
        lea     rsi,[reserved]
        lea     rdx,[size_key]
        call    config_number
        jc      .records
        inc     eax
        cmp     eax,11
        jb      .records
        cmp     eax,28
        ja      .records
        mov     [cell],eax
.records:
        xor     r12d,r12d
.record:
        lea     rsi,[reserved]
        lea     rdx,[record_keys]
        mov     rdx,[rdx+r12*8]
        call    config_number
        jc      .name
        lea     rdi,[best]
        mov     [rdi+r12*4],eax
.name:
        lea     rsi,[reserved]
        lea     rdx,[champ_keys]
        mov     rdx,[rdx+r12*8]
        call    config_value
        jc      .next_record
        cmp     ecx,15
        mov     eax,15
        cmova   ecx,eax
        imul    eax,r12d,16
        lea     rdi,[champions]
        add     rdi,rax
        rep movsb
        mov     byte [rdi],0
.next_record:
        inc     r12d
        cmp     r12d,2
        jb      .record
        xor     r12d,r12d
.binding:
        lea     rsi,[shortcuts]
        lea     rdx,[binding_keys]
        mov     rdx,[rdx+r12*8]
        call    config_value
        jc      .next_binding
        mov     al,[rsi]
        cmp     ecx,1
        je      .lower
        cmp     ecx,3
        jne     .next_binding
        mov     eax,[rsi]
        and     eax,0xffffff
        or      eax,0x202020
        cmp     eax,'tab'
        jne     .next_binding
        mov     al,9
        jmp     .bind
.lower:
        cmp     al,'A'
        jb      .bind
        cmp     al,'Z'
        ja      .bind
        add     al,32
.bind:
        lea     rdi,[keys]
        mov     [rdi+r12],al
.next_binding:
        inc     r12d
        cmp     r12d,7
        jb      .binding
        lea     rsi,[prefs]
        lea     rdx,[theme_key]
        call    config_value
        jc      .speed
        cmp     ecx,63
        ja      .speed
        lea     rdi,[theme]
        rep movsb
        mov     byte [rdi],0
        lea     rsi,[theme]
        lea     rdx,[deco_key]
        call    config_number
        jc      .colors
        mov     [decorations],eax
.colors:
        lea     r13,[color_keys]
        xor     r12d,r12d
.color:
        lea     rsi,[theme]
        mov     rdx,r13
        call    config_value
        jc      .next_color
        call    read_rgb
        jc      .next_color
        lea     rdi,[palette]
        mov     [rdi+r12*4],eax
.next_color:
        cmp     byte [r13],0
        lea     r13,[r13+1]
        jne     .next_color
        inc     r12d
        cmp     r12d,COLOR_COUNT
        jb      .color
.speed:
        mov     ecx,[base_period]
        sub     ecx,4
        cmp     ecx,1
        mov     edx,1
        cmovl   ecx,edx
        mov     eax,200
        xor     edx,edx
        div     ecx
        mov     [speed_interval],eax
        ret
read_ini:
        lea     rsi,[ini]
        mov     edx,INI_MAX
        jmp     load_bounded
config_value:
        lea     rdi,[ini]
        mov     ecx,[ini_len]
        jmp     ini_value
config_number:
        call    config_value
        jc      .done
        xor     eax,eax
        test    ecx,ecx
        jz      .bad
.next:
        movzx   edx,byte [rsi]
        sub     edx,'0'
        cmp     edx,9
        ja      .bad
        cmp     eax,99999999
        ja      .bad
        imul    eax,10
        add     eax,edx
        inc     rsi
        loop    .next
        clc
.done:
        ret
.bad:
        stc
        ret
read_rgb:
        lea     r8,[rsi+rcx]
        xor     r9d,r9d
        mov     r10d,3
.part:
        xor     edx,edx
        xor     ecx,ecx
.next:
        cmp     rsi,r8
        jae     .flush
        movzx   eax,byte [rsi]
        inc     rsi
        cmp     al,','
        je      .flush
        cmp     al,' '
        jbe     .next
        sub     eax,'0'
        cmp     eax,9
        ja      .bad
        imul    edx,10
        add     edx,eax
        cmp     edx,255
        ja      .bad
        inc     ecx
        jmp     .next
.flush:
        test    ecx,ecx
        jz      .bad
        shl     r9d,8
        or      r9d,edx
        dec     r10d
        jnz     .part
        cmp     rsi,r8
        jne     .bad
        mov     eax,r9d
        clc
        ret
.bad:
        stc
        ret

save_size:
        mov     eax,[cell]
        dec     eax
        lea     rdi,[value_buf]
        call    format_decimal
        lea     rdx,[size_key]
        lea     r13,[value_buf]
        call    update_reserved
        jmp     write_ini
save_record:
        movzx   r12d,byte [mode]
        mov     eax,[score]
        lea     rdi,[best]
        mov     [rdi+r12*4],eax
        lea     rdi,[value_buf]
        call    format_decimal
        lea     rdi,[record_keys]
        mov     rdx,[rdi+r12*8]
        lea     r13,[value_buf]
        call    update_reserved
        imul    eax,r12d,16
        lea     rdi,[champions]
        add     rdi,rax
        lea     rsi,[champion]
        mov     ecx,16
        rep movsb
        lea     rdi,[champ_keys]
        mov     rdx,[rdi+r12*8]
        lea     r13,[champion]
        call    update_reserved
write_ini:
        cmp     dword [ini_len],0
        je      .out
        xor     edi,edi
        lea     rsi,[user_ini]
        lea     rdx,[ini]
        mov     r10d,[ini_len]
        mov     eax,11
        syscall
.out:
        ret
; Replace only a value in the original file, preserving comments and other keys.
update_reserved:
        lea     rdi,[ini]
        mov     ecx,[ini_len]
        lea     rsi,[reserved]
        mov     r8,r13
        mov     r9d,INI_MAX
        call    ini_store
        test    eax,eax
        js      .out
        mov     [ini_len],eax
.out:
        ret
defaults dd 0x000000,0x232300,0x1111ff,0x6b6bff,0xff8800,0x4488ff,0x55ff55,0x11ff11,0xff1111,0xffff11,0xff7777,0xff9900,0xffdd44,0xffff11,0xffffff,0xffffff,0xffffff,0xffffff,0xffffff,0xffffff,0xffffff,0xffffff,0xdddddd,0x000000,0x5f8700,0xaaaa00,0x000000,0x000000
color_keys db 'Background_color',0,'Decorations_color',0,'Snake_color',0,'Snake_head_color',0,'Lives_in_head_number_color',0,'Snake_picture_color',0,'Version_picture_color',0,'Pause_picture_color',0,'Game_over_picture_color',0,'You_win_picture_color',0,'Navigation_string_color',0,'Game_over_string_color',0,'Game_over_hiscore_color',0,'Eat_color',0,'Score_number_color',0,'Score_string_color',0,'Level_number_color',0,'Level_string_color',0,'Hiscore_number_color',0,'Hiscore_string_color',0,'Champion_string_color',0,'Champion_name_color',0,'Button_color',0,'Button_text_color',0,'Stone_color',0,'Splash_background_color',0,'Splash_level_string_color',0,'Splash_level_number_color',0
default_keys db 'hjkl',9,'ui'
user_ini db '/SNAKE.INI',0
stock_ini db '/SETTINGS/SNAKE.INI',0
prefs db 'Preferences',0
reserved db 'Reserved',0
shortcuts db 'Shortcuts',0
speed_key db 'Speed',0
smart_key db 'Smart_reverse',0
titles_key db 'Draw_level_name_in_window_title',0
separator_key db 'Separating_symbol',0
lives_key db 'Show_lives_style',0
theme_key db 'Theme',0
size_key db 'Square_side_length',0
deco_key db 'Decorations',0
record_keys dq classic_score,levels_score
champ_keys dq classic_name,levels_name
classic_score db 'Hiscore_classic',0
levels_score db 'Hiscore_levels',0
classic_name db 'Champion_name_classic',0
levels_name db 'Champion_name_levels',0
binding_keys dq key_left,key_down,key_up,key_right,key_reverse,key_inc,key_dec
key_left db 'Move_left',0
key_down db 'Move_down',0
key_up db 'Move_up',0
key_right db 'Move_right',0
key_reverse db 'Reverse',0
key_inc db 'Increase',0
key_dec db 'Decrease',0
