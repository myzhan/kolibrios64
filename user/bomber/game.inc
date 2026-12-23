; Generated from programs/games/bomber/bomber.asm by tools/gen-bomber.py.
SK_SPACE equ 0x39
SK_CTRL equ 0x1D
SK_UP equ 0x48
SK_DOWN equ 0x50
SK_LEFT equ 0x4B
SK_RIGHT equ 0x4D
SK_ESC equ 0x01
INIT_PLANE_X equ 20
INIT_PLANE_Y equ 20
BACK_COLOR equ 0x9bcdfa
GROUND_COLOR equ 0x808080
BANG_COLOR equ 0xB0140E
ANIM_PLANE_BMP_PIXELS_COUNT equ 22*32*32
WINDOW_WIDTH equ 800
WINDOW_HEIGHT equ 600
GROUNG_HEIGHT equ 100
CITY_OFFSET equ (WINDOW_WIDTH-32*20)/2
MAX_BOMBS equ 8
GRAVY_ACCEL equ 1
BOMB_DELAY equ 12
MAX_LEVEL equ 5
ACKACK_BULLET_SPEED equ 17
BULLET_SIZE equ 7
MAX_SOUNDS equ 8
VOLUME_BOMBFLY equ 16
VOLUME_BOMBBANG equ 28
VOLUME_ACKACK equ 24
VOLUME_PLANE equ 48
VOLUME_ARW equ 16
state_initial:
_game_state = $ - state_initial
        dd ?
_delay = $ - state_initial
        dd 6
_timer_x2 = $ - state_initial
        dd ?
_timer_x4 = $ - state_initial
        dd ?
_game_over_time = $ - state_initial
        dd ?
_flag_air_raid_warning = $ - state_initial
        dd ?
_flag_bomberdatabin_ok = $ - state_initial
        dd ?
_last_value_timecount = $ - state_initial
        dd ?
_X_plane = $ - state_initial
        dd ?
_Y_plane = $ - state_initial
        dd ?
_last_XY_plane = $ - state_initial
        dd ?
_VX_plane = $ - state_initial
        dd ?
_addit_VY_plane = $ - state_initial
        dd ?
_plane_state = $ - state_initial
        dd ?
_plane_state_step = $ - state_initial
        dd ?
_plane_health = $ - state_initial
        dd ?
_bomb_count = $ - state_initial
        dd ?
_bomb_array = $ - state_initial
        rd 4*MAX_BOMBS
_bomb_delay_time = $ - state_initial
        dd ?
_bang_array = $ - state_initial
        rd 2*MAX_BOMBS
_anim_pos_plane = $ - state_initial
        dd ?
_anim_array_uturn_rl = $ - state_initial
        dd 0,1,2,3,4,5,6,7,8
_anim_array_uturn_lr = $ - state_initial
        dd 8,7,6,9,10,11,2,1,0
_anim_array_barrel_r = $ - state_initial
        dd 0,1,2,12,13,14,15,16,0
_anim_array_barrel_l = $ - state_initial
        dd 8,17,18,19,20,21,6,7,8
cur_level = $ - state_initial
_city = $ - state_initial
        rw 32
_ackack = $ - state_initial
        rw 32
_ackack_bullet = $ - state_initial
        rd 32
_level_num = $ - state_initial
        dd 1
levels = $ - state_initial
_level1_city = $ - state_initial
        dw 0, 0, 0, 6, 5, 6, 5, 6, 3, 3, 3, 3, 3, 6, 7, 8, 8, 7, 6, 3, 3, 3, 3, 3, 6, 5, 6, 5, 6, 0, 0, 0
_level1_ackack = $ - state_initial
        dw 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
_level2_city = $ - state_initial
        dw 0, 0, 0, 5, 5, 2, 5, 7, 7, 2, 7, 9, 9, 9, 2, 9, 9, 2, 9, 9, 9, 7, 2, 7, 7, 5, 2, 5, 5, 0, 0, 0
_level2_ackack = $ - state_initial
        dw 0, 0, 0, 0, 0, 1, 0, 0, 0, 3, 0, 0, 0, 0, 5, 0, 0, 6, 0, 0, 0, 0, 4, 0, 0, 0, 2, 0, 0, 0, 0, 0
_level3_city = $ - state_initial
        dw 0, 0, 0,12,12,12, 9, 9, 9,12,12,12, 9, 7, 5, 3, 3, 5, 7, 9,12,12,12, 9, 9, 9,12,12,12, 0, 0, 0
_level3_ackack = $ - state_initial
        dw 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 4, 0, 3, 0, 2, 1, 1, 2, 0, 3, 0, 5, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0
_level4_city = $ - state_initial
        dw 0, 0, 0,12,12,12, 3,12,12,12, 3, 1, 1, 6,12,18, 18,12, 6, 1, 1, 3,12,12,12, 3,12,12,12, 0, 0, 0
_level4_ackack = $ - state_initial
        dw 0, 0, 0, 0, 5, 0, 1, 0, 0, 0, 1, 0, 3, 0, 0, 2, 6, 0, 0, 3, 0, 1, 0, 4, 0, 1, 0, 0, 0, 0, 0, 0
_level5_city = $ - state_initial
        dw 0, 5,10,10,10,10,15,15,15,15,17,17,17,17, 1,15, 15, 1,17,17,17,17,15,15,15,15,10,10,10,10, 5, 0
_level5_ackack = $ - state_initial
        dw 0, 8, 0, 9, 9, 0, 3, 3, 3, 3, 0, 0, 0, 0, 5, 1, 2, 5, 0, 0, 0, 0, 4, 4, 4, 4, 0,10,10, 0, 7, 0
_count_sounds = $ - state_initial
        dd ?
_array_sounds = $ - state_initial
        rd 2*MAX_SOUNDS
_channel_sound_plane = $ - state_initial
        dd ?
_channel_sound_arw = $ - state_initial
        dd ?
_array_bombsoundchannels = $ - state_initial
        rd MAX_BOMBS
_set_volume = $ - state_initial
        dd 8
_window_caption = $ - state_initial
        db 'Soft landing',0
_text_game_over = $ - state_initial
          db 'G A M E   O V E R', 0
_text_level_complete = $ - state_initial
        db 'L E V E L   C O M P L E T E', 0
_text_intro_title = $ - state_initial
        db '  S O F T   L A N D I N G', 0
_text_intro_description1 = $ - state_initial
        db 'Provide a soft landing, clearing the runway from the city buildings', 0
_text_intro_key_controls = $ - state_initial
        db '   Control keys:', 0
_text_intro_key_ctrl = $ - state_initial
        db ' CTRL - drop a bomb', 0
_text_intro_key_space = $ - state_initial
        db 'SPACE - do a barrel roll', 0
_text_intro_select_level = $ - state_initial
        db '      Use UP and DOWN arrow keys to select the game level:', 0
_text_intro_level_num = $ - state_initial
        db ' LEVEL', 0
_text_intro_set_volume = $ - state_initial
        db   '      Use LEFT and RIGHT arrow keys for setting volume:', 0
_text_intro_volume_num = $ - state_initial
        db 'VOLUME', 0
_text_intro_start_space = $ - state_initial
          db 'Press SPACE for start game', 0
_text_intro_exit_key = $ - state_initial
          db 'Esc - exit', 0
bmp_plane = $ - state_initial
        file 'plane.bmp':54
bmp_bomb = $ - state_initial
        file 'bomb.bmp':54
bmp_tile = $ - state_initial
        file 'tile.bmp':54
bmp_ackack = $ - state_initial
        file 'ackack.bmp':54
        db 0
state_end:
handle_key:
        push rax
key_SPACE:
        cmp ah, SK_SPACE
        jne key_SPACE_end
        cmp dword [r15+_game_state], 1
        je key_SPACE_do_a_barrel_roll
key_SPACE_start_game:
        mov dword [r15+_game_state], 1
        call init_game_state
        jmp key_SPACE_end
key_SPACE_do_a_barrel_roll:
        mov eax, dword [r15+_plane_state]
        cmp eax, 0
        je key_SPACE_do_a_barrel_roll_r
        cmp eax, 1
        je key_SPACE_do_a_barrel_roll_l
        jmp key_SPACE_end
key_SPACE_do_a_barrel_roll_r:
        mov eax,dword [r15+_X_plane]
        cmp eax, WINDOW_WIDTH-130-32
        jg key_SPACE_end
        mov dword [r15+_plane_state], 4
        mov dword [r15+_plane_state_step], 0
        jmp key_SPACE_end
key_SPACE_do_a_barrel_roll_l:
        mov eax,dword [r15+_X_plane]
        cmp eax, 130
        jl key_SPACE_end
        mov dword [r15+_plane_state], 5
        mov dword [r15+_plane_state_step], 0
key_SPACE_end:
        pop rax
key_CTRL:
        cmp ah, SK_CTRL
        jne key_CTRL_end
        call bomb_drop
key_CTRL_end:
key_UP:
        cmp ah, SK_UP
        jne key_UP_end
        cmp dword [r15+_game_state], 0
        jne key_UP_end
        mov ebx, dword [r15+_level_num]
        inc ebx
        mov dword [r15+_level_num], ebx
        cmp ebx, MAX_LEVEL
        jbe key_UP_no_max
        mov dword [r15+_level_num], MAX_LEVEL
key_UP_no_max:
        call draw_level_num
key_UP_end:
key_DOWN:
        cmp ah, SK_DOWN
        jne key_DOWN_end
        cmp dword [r15+_game_state], 0
        jne key_DOWN_end
        mov ebx, dword [r15+_level_num]
        dec ebx
        mov dword [r15+_level_num], ebx
        cmp ebx, 1
        jae key_DOWN_no_min
        mov dword [r15+_level_num], 1
key_DOWN_no_min:
        call draw_level_num
key_DOWN_end:
key_LEFT:
        cmp ah, SK_LEFT
        jne key_LEFT_end
        cmp dword [r15+_game_state], 0
        jne key_LEFT_end
        mov ebx, dword [r15+_set_volume]
        dec ebx
        cmp ebx, 0
        jge @f
        mov ebx, 0
@@:
        mov dword [r15+_set_volume], ebx
        shl ebx, 4
        call draw_volume_num
key_LEFT_end:
key_RIGHT:
        cmp ah, SK_RIGHT
        jne key_RIGHT_end
        cmp dword [r15+_game_state], 0
        jne key_RIGHT_end
        mov ebx, dword [r15+_set_volume]
        inc ebx
        cmp ebx, 8
        jle @f
        mov ebx, 8
@@:
        mov dword [r15+_set_volume], ebx
        shl ebx, 4
        call draw_volume_num
key_RIGHT_end:
key_ESC:
        cmp ah, SK_ESC
        jne key_ESC_end
        jmp close_button
key_ESC_end:
        ret
init_game_state:
        mov dword [r15+_game_over_time], 0
        mov dword [r15+_X_plane], INIT_PLANE_X
        mov dword [r15+_Y_plane], INIT_PLANE_Y
        mov dword [r15+_VX_plane], 4
        mov dword [r15+_plane_state], 0
        mov dword [r15+_anim_pos_plane], 0
        mov dword [r15+_plane_health], 100
        mov dword [r15+_timer_x2], 0
        mov dword [r15+_timer_x4], 0
        mov dword [r15+_bomb_count], 0
        mov dword [r15+_bomb_delay_time], 0
        mov dword [r15+_addit_VY_plane], 0
        mov dword [r15+_flag_air_raid_warning], 0
        call load_level
        mov ebx, _bang_array
        xor ecx, ecx
igs_bang_array_loop:
        cmp ecx, MAX_BOMBS
        jae igs_bang_array_loop_end
        mov eax, -1
        mov [r15+rbx], eax
        add ebx, 8
        inc ecx
        jmp igs_bang_array_loop
igs_bang_array_loop_end:
        mov ebx, _ackack_bullet
        xor ecx, ecx
igs_bullet_array_loop:
        cmp ecx, 32
        jae igs_bullet_array_loop_end
        mov eax, 0
        mov [r15+rbx], eax
        add ebx, 4
        inc ecx
        jmp igs_bullet_array_loop
igs_bullet_array_loop_end:
        call draw_window
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        play 4, VOLUME_PLANE
@@:
        mov dword [r15+_channel_sound_plane], eax
        mov dword [r15+_channel_sound_arw], -1
        ret
game_over:
        mov dword [r15+_game_over_time], 30
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2 - 50)*65536 + 30
        mov ecx,0x80000000
        mov edx,_text_game_over
        call paint
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        stop dword [r15+_channel_sound_plane]
@@:
        ret
game_over_timer:
        mov ebx, dword [r15+_game_over_time]
        cmp ebx, 0
        je got_end
        dec ebx
        mov dword [r15+_game_over_time], ebx
        cmp ebx, 0
        jg got_end
        mov dword [r15+_game_state], 0
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        call stop_all
@@:
        call draw_window
        call draw_intro
got_end:
        ret
next_level:
        push rax
        mov dword [r15+_game_over_time], 1
        mov eax, dword [r15+_level_num]
        inc eax
        cmp eax, MAX_LEVEL
        jbe next_level_no_overmax
        mov eax, MAX_LEVEL
next_level_no_overmax:
        mov dword [r15+_level_num], eax
        pop rax
        ret
check_level_complete:
        push rax
        push rbx
        push rcx
        push rdx
        mov edx, 0
        mov ebx, _city
        xor ecx, ecx
clc_loop:
        cmp ecx, 32
        jae clc_loop_end
        xor eax, eax
        mov ax, [r15+rbx]
        cmp eax, 0
        je clc_no_buildings
        mov edx, 1
        jmp clc_loop_end
clc_no_buildings:
        add ebx, 2
        inc ecx
        jmp clc_loop
clc_loop_end:
        cmp edx, 0
        jne clc_end
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2 - 70)*65536 + 30
        mov ecx,0x80000000
        mov edx,_text_level_complete
        call paint
        mov dword [r15+_addit_VY_plane], 3
        call air_raid_warning_off
clc_end:
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
draw_plane_health:
        mov ebx, 5*0x00010000 + 100
        mov ecx, 5*0x00010000 + 10
        mov edx, 0x00000000
        mov eax, 13
        call paint
        mov ebx, dword [r15+_plane_health]
        add ebx, 5*0x00010000
        mov edx, 0x00008000
        call paint
        ret
air_raid_warning_on:
        push rax
        cmp dword [r15+_flag_air_raid_warning], 1
        je .end
        mov dword [r15+_flag_air_raid_warning], 1
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        play 5, VOLUME_ARW
@@:
        mov dword [r15+_channel_sound_arw], eax
.end:
        pop rax
        ret
air_raid_warning_off:
        cmp dword [r15+_flag_air_raid_warning], 0
        je .end
        mov dword [r15+_flag_air_raid_warning], 0
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne .end
        stop dword [r15+_channel_sound_arw]
.end:
        ret
flight_control_plane:
        mov eax,dword [r15+_X_plane]
        add eax, dword [r15+_VX_plane]
        mov dword [r15+_X_plane], eax
        cmp eax, WINDOW_WIDTH-60-32
        jl fcp_set_utunr_rl
        mov ebx, dword [r15+_plane_state]
        cmp ebx, 0
        jne fcp_set_utunr_rl
        mov dword [r15+_plane_state],2
        mov dword [r15+_plane_state_step], 0
fcp_set_utunr_rl:
        cmp eax, 60
        jg fcp_set_utunr_lr
        mov ebx, dword [r15+_plane_state]
        cmp ebx, 1
        jne fcp_set_utunr_lr
        mov dword [r15+_plane_state],3
        mov dword [r15+_plane_state_step], 0
fcp_set_utunr_lr:
        mov eax, dword [r15+_timer_x2]
        cmp eax, 0
        jne fcp_timex2_end
        mov eax, dword [r15+_plane_state]
        cmp eax, 2
        jne fcp_uturn_rl_end
        mov eax, dword [r15+_plane_state_step]
        mov ebx, 4
        sub ebx, eax
        mov dword [r15+_VX_plane], ebx
        inc eax
        mov dword [r15+_plane_state_step], eax
        cmp eax, 9
        jne fcp_uturn_rl_end
        mov dword [r15+_plane_state], 1
fcp_uturn_rl_end:
        mov eax, dword [r15+_plane_state]
        cmp eax, 3
        jne fcp_uturn_lr_end
        mov eax, dword [r15+_plane_state_step]
        mov ebx, -4
        add ebx, eax
        mov dword [r15+_VX_plane], ebx
        inc eax
        mov dword [r15+_plane_state_step], eax
        cmp eax, 9
        jne fcp_uturn_lr_end
        mov dword [r15+_plane_state], 0
fcp_uturn_lr_end:
        mov eax, dword [r15+_plane_state]
        cmp eax, 4
        jne fcp_barrel_r_end
        mov eax, dword [r15+_plane_state_step]
        inc eax
        mov dword [r15+_plane_state_step], eax
        cmp eax, 8
        jne fcp_barrel_r_end
        mov dword [r15+_plane_state], 0
fcp_barrel_r_end:
        mov eax, dword [r15+_plane_state]
        cmp eax, 5
        jne fcp_barrel_l_end
        mov eax, dword [r15+_plane_state_step]
        inc eax
        mov dword [r15+_plane_state_step], eax
        cmp eax, 8
        jne fcp_barrel_l_end
        mov dword [r15+_plane_state], 1
fcp_barrel_l_end:
        call animation_plane
fcp_timex2_end:
        mov eax, dword [r15+_timer_x4]
        cmp eax, 0
        jne fcp_timex4_end
        mov eax,dword [r15+_Y_plane]
        add eax, 1
        mov dword [r15+_Y_plane], eax
fcp_timex4_end:
        mov eax,dword [r15+_Y_plane]
        mov ebx,dword [r15+_addit_VY_plane]
        add eax, ebx
        mov dword [r15+_Y_plane], eax
        mov eax,dword [r15+_Y_plane]
        cmp eax, WINDOW_HEIGHT - GROUNG_HEIGHT - 32
        jl fcp_end_plane_landing
        mov dword [r15+_addit_VY_plane], 0
        mov ebx, dword [r15+_plane_state]
        cmp ebx, 6
        je fcp_end_plane_landing
        cmp ebx, 0
        jne fcp_horiz_fly
        mov dword [r15+_plane_state], 6
fcp_horiz_fly:
        mov eax, WINDOW_HEIGHT - GROUNG_HEIGHT - 32
fcp_end_plane_landing:
        cmp eax, WINDOW_HEIGHT - GROUNG_HEIGHT - 32 + 6
        jle fcp_no_plane_underground
        mov eax, WINDOW_HEIGHT - GROUNG_HEIGHT - 32 + 6
        mov ebx, dword [r15+_X_plane]
        cmp ebx, WINDOW_WIDTH - 60-32
        jl fcp_no_end_level
        call next_level
fcp_no_end_level:
fcp_no_plane_underground:
        mov dword [r15+_Y_plane], eax
        ret
animation_plane:
        mov eax, dword [r15+_plane_state]
        cmp eax, 0
        jne ap_state0_end
        mov dword [r15+_anim_pos_plane], 0
ap_state0_end:
        mov eax, dword [r15+_plane_state]
        cmp eax, 1
        jne ap_state1_end
        mov dword [r15+_anim_pos_plane], 8
ap_state1_end:
        mov eax, dword [r15+_plane_state]
        cmp eax, 5
        ja ap_state2345_end
        cmp eax, 2
        jb ap_state2345_end
        sub eax, 2
        mov ebx, eax
        shl eax, 3
        add eax, ebx
        add eax, dword [r15+_plane_state_step]
        shl eax, 2
        add eax, _anim_array_uturn_rl
        mov ebx, [r15+rax]
        mov dword [r15+_anim_pos_plane], ebx
ap_state2345_end:
        mov eax, dword [r15+_plane_state]
        cmp eax, 6
        jne ap_state6_end
        mov dword [r15+_anim_pos_plane], 22
ap_state6_end:
        ret
draw_plane:
        mov eax, 13
        mov ebx,dword [r15+_last_XY_plane]
        and ebx, 0xffff0000
        add ebx, 32
        mov ecx,dword [r15+_last_XY_plane]
        shl ecx, 16
        add ecx, 32
        mov edx, BACK_COLOR
        call paint
        mov ebx, dword [r15+_anim_pos_plane]
        shl ebx, 10
        mov eax, ebx
        add ebx, eax
        add ebx, eax
        add ebx, bmp_plane
        mov edx,dword [r15+_X_plane]
        shl edx, 16
        add edx,dword [r15+_Y_plane]
        mov dword [r15+_last_XY_plane], edx
        mov eax,7
        mov ecx,32*65536+32
        call paint
        ret
plane_interaction:
        push rax
        push rbx
        push rcx
        push rdx
        mov eax, dword [r15+_X_plane]
        mov ebx, dword [r15+_Y_plane]
        add ebx, 16
        mov ecx, dword [r15+_VX_plane]
        cmp ecx, 0
        jl pi_no_positive_vx
        add eax, 32
pi_no_positive_vx:
        mov edx, eax
        sub eax, CITY_OFFSET
        cmp eax, 0
        jl pi_out_of_city
        cmp eax, 32*20
        jg pi_out_of_city
        add eax, 10
        mov ecx, eax
        shr eax, 4
        shr ecx, 6
        sub eax, ecx
        shr ecx, 2
        add eax, ecx
        shr ecx, 2
        sub eax, ecx
        dec eax
        call clamp_column
        mov esi, eax
        shl esi, 1
        add esi, _city
        mov eax, edx
        xor ecx, ecx
        mov cx, [r15+rsi]
        mov edx, ecx
        shl ecx, 4
        shl edx, 2
        add ecx, edx
        mov edx, WINDOW_HEIGHT - GROUNG_HEIGHT
        sub edx, ecx
        cmp ebx, edx
        jl pi_no_crash
        mov dword [r15+_plane_health], 0
        call bang_add
        call game_over
pi_no_crash:
pi_out_of_city:
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
bomb_drop:
        mov eax, dword [r15+_plane_health]
        cmp eax, 0
        jle bomb_drop_end
        mov eax, dword [r15+_plane_state]
        cmp eax, 3
        ja bomb_drop_end
        mov eax, dword [r15+_bomb_delay_time]
        cmp eax, 0
        jne bomb_drop_end
        mov dword [r15+_bomb_delay_time], BOMB_DELAY
        mov eax, dword [r15+_bomb_count]
        cmp eax, MAX_BOMBS-1
        jae bomb_drop_end
        inc eax
        mov dword [r15+_bomb_count], eax
        dec eax
        shl eax, 4
        add eax, _bomb_array
        mov ebx, dword [r15+_X_plane]
        mov [r15+rax], ebx
        add eax, 4
        mov ebx, dword [r15+_Y_plane]
        add ebx, 30
        mov [r15+rax], ebx
        add eax, 4
        mov ebx, dword [r15+_VX_plane]
        cmp ebx, 0
        jge bomb_drop_pos_dir_vx
bomb_drop_neg_dir_vx:
        neg ebx
        shr ebx, 1
        neg ebx
        jmp bomb_drop_dir_vx_end
bomb_drop_pos_dir_vx:
        shr ebx, 1
bomb_drop_dir_vx_end:
        mov [r15+rax], ebx
        add eax, 4
        mov ebx, 0
        mov [r15+rax], ebx
        push rcx
        mov ecx, dword [r15+_bomb_count]
        dec ecx
        call bombfly_sound_start
        pop rcx
bomb_drop_end:
        ret
bomb_proc:
        mov eax, dword [r15+_bomb_delay_time]
        cmp eax, 0
        je bomb_proc_delay_timer_end
        dec eax
        mov dword [r15+_bomb_delay_time], eax
bomb_proc_delay_timer_end:
        mov eax, dword [r15+_bomb_count]
        cmp eax, 0
        je bomb_proc_end
        xor ecx, ecx
bomb_proc_loop:
        cmp ecx, dword [r15+_bomb_count]
        jae bomb_proc_end
        mov ebx, ecx
        shl ebx, 4
        add ebx, _bomb_array
        call bomb_hide
        add ebx, 4*3
        mov eax, dword [r15+_timer_x2]
        cmp eax, 0
        jne bomb_proc_gravity_accel_end
        mov eax, [r15+rbx]
        add eax, GRAVY_ACCEL
        mov [r15+rbx], eax
bomb_proc_gravity_accel_end:
        sub ebx, 4*3
        mov eax, [r15+rbx]
        add ebx, 4*2
        mov edx, [r15+rbx]
        add eax, edx
        sub ebx, 4*2
        mov [r15+rbx], eax
        push rax
        add ebx, 4
        mov eax, [r15+rbx]
        add ebx, 4*2
        mov edx, [r15+rbx]
        add eax, edx
        sub ebx, 4*2
        mov [r15+rbx], eax
        push rax
        sub ebx, 4
        pop rdx
        pop rax
        cmp eax, 10
        jle bomb_proc_delete_bomb
        cmp eax, WINDOW_WIDTH - 36
        jge bomb_proc_delete_bomb
        push rax
        push rbx
        mov ebx, edx
        call bomb_check_detonation
        cmp eax, 1
        pop rbx
        pop rax
        je bomb_proc_interaction_with_world
        cmp edx, WINDOW_HEIGHT - GROUNG_HEIGHT
        jae bomb_proc_interaction_with_world
        jmp bomb_proc_interaction_end
bomb_proc_interaction_with_world:
        push rax
        push rbx
        mov ebx, edx
        call bang_add
        call air_raid_warning_on
        pop rbx
        pop rax
bomb_proc_delete_bomb:
        call bomb_delete
        dec ecx
        mov eax, dword [r15+_bomb_count]
        dec eax
        mov dword [r15+_bomb_count], eax
        jmp bomb_proc_draw_end
bomb_proc_interaction_end:
        call bomb_draw
bomb_proc_draw_end:
        inc ecx
        jmp bomb_proc_loop
bomb_proc_end:
        ret
bomb_delete:
        push rax
        push rbx
        push rcx
        push rdx
        call bombfly_sound_stop
        inc ecx
bomb_delete_loop:
        cmp ecx, dword [r15+_bomb_count]
        jae bomb_delete_loop_end
        mov ebx, ecx
        shl ebx, 4
        add ebx, _bomb_array
        dec ecx
        mov edx, ecx
        shl edx, 4
        add edx, _bomb_array
        inc ecx
        mov eax, [r15+rbx]
        mov [r15+rdx], eax
        add ebx,4
        add edx,4
        mov eax, [r15+rbx]
        mov [r15+rdx], eax
        add ebx,4
        add edx,4
        mov eax, [r15+rbx]
        mov [r15+rdx], eax
        add ebx,4
        add edx,4
        mov eax, [r15+rbx]
        mov [r15+rdx], eax
        inc ecx
        jmp bomb_delete_loop
bomb_delete_loop_end:
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
bomb_hide:
        push rax
        push rbx
        push rcx
        push rdx
        mov eax, 13
        mov edx, ebx
        mov ebx, [r15+rdx]
        shl ebx, 16
        add ebx, 16
        add edx, 4
        mov ecx, [r15+rdx]
        shl ecx, 16
        add ecx, 16
        mov edx, BACK_COLOR
        call paint
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
bomb_draw:
        push rax
        push rbx
        push rcx
        push rdx
        mov edx, [r15+rbx]
        shl edx, 16
        add ebx, 4
        mov eax, [r15+rbx]
        add edx, eax
        add ebx, 4
        mov eax, [r15+rbx]
        add ebx, 4
        mov ecx, [r15+rbx]
        xor ebx, ebx
        cmp ecx, 3
        jl bomb_draw_midspeed_end
        inc ebx
bomb_draw_midspeed_end:
        cmp ecx, 9
        jl bomb_draw_highspeed_end
        inc ebx
bomb_draw_highspeed_end:
        cmp eax, 0
        jge bomb_draw_left_dir_end
        add ebx, 3
bomb_draw_left_dir_end:
        shl ebx, 8
        mov eax, ebx
        add ebx, eax
        add ebx, eax
        add ebx, bmp_bomb
        mov eax,7
        mov ecx,16*65536+16
        call paint
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
bomb_check_detonation:
        push rcx
        push rdx
        add eax, 8
        add ebx, 8
        sub eax, CITY_OFFSET
        cmp eax, 0
        jl bcd_out_of_city
        cmp eax, 32*20
        jg bcd_out_of_city
        add eax, 10
        mov ecx, eax
        shr eax, 4
        shr ecx, 6
        sub eax, ecx
        shr ecx, 2
        add eax, ecx
        shr ecx, 2
        sub eax, ecx
        dec eax
        call clamp_column
        mov esi, eax
        shl esi, 1
        add esi, _city
        mov edx, WINDOW_HEIGHT - GROUNG_HEIGHT
        sub edx, ebx
        mov ebx, edx
        cmp ebx, 0
        jg bcd_no_neg_value_Y
        xor ecx, ecx
        mov cx, [r15+rsi]
        xor ebx, ebx
        jmp bcd_damage
bcd_no_neg_value_Y:
        add ebx, 10
        mov ecx, ebx
        shr ebx, 4
        shr ecx, 6
        sub ebx, ecx
        shr ecx, 2
        add ebx, ecx
        shr ecx, 2
        sub ebx, ecx
        xor ecx, ecx
        mov cx, [r15+rsi]
        cmp ebx, ecx
        jg bcd_no_detonation
bcd_damage:
        mov edx, ecx
        mov ecx, ebx
        sub ecx, 2
        cmp ecx, 0
        jge bcd_no_neg_value_H
        xor ecx, ecx
bcd_no_neg_value_H:
        mov [r15+rsi], cx
        call clear_tiles
        call ackack_check_bombing
        dec eax
        cmp eax, 0
        jl bcd_damage_left_end
        sub esi, 2
        xor ecx, ecx
        mov cx, [r15+rsi]
        mov edx, ecx
        push rcx
        sub ecx, ebx
        inc ecx
        cmp ecx, 2
        pop rcx
        ja bcd_damage_left_end
        dec ecx
        cmp ecx, 0
        jge bcd_no_neg_value_HL
        xor ecx, ecx
bcd_no_neg_value_HL:
        mov [r15+rsi], cx
        call clear_tiles
        call ackack_check_bombing
bcd_damage_left_end:
        inc eax
        inc eax
        cmp eax, 32
        jge bcd_damage_right_end
        lea esi, [rax*2+_city]
        xor ecx, ecx
        mov cx, [r15+rsi]
        mov edx, ecx
        push rcx
        sub ecx, ebx
        inc ecx
        cmp ecx, 2
        pop rcx
        ja bcd_damage_right_end
        dec ecx
        cmp ecx, 0
        jge bcd_no_neg_value_HR
        xor ecx, ecx
bcd_no_neg_value_HR:
        mov [r15+rsi], cx
        call clear_tiles
        call ackack_check_bombing
bcd_damage_right_end:
        call check_level_complete
bcd_detonation:
        mov eax, 1
        jmp bcd_end
bcd_no_detonation:
        mov eax, 0
        jmp bcd_end
bcd_out_of_city:
        mov eax, 1
        cmp ebx, WINDOW_HEIGHT - GROUNG_HEIGHT
        jge bcd_end
        mov eax, 0
bcd_end:
        pop rdx
        pop rcx
        ret
bombfly_sound_start:
        push rax
        push rbx
        push rcx
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        play 1, VOLUME_BOMBFLY
@@:
        mov ebx, ecx
        shl ebx, 2
        add ebx, _array_bombsoundchannels
        mov [r15+rbx], eax
        pop rcx
        pop rbx
        pop rax
        ret
bombfly_sound_stop:
        push rax
        push rbx
        push rcx
        mov ebx, ecx
        shl ebx, 2
        add ebx, _array_bombsoundchannels
        mov eax, [r15+rbx]
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        stop eax
@@:
        inc ecx
.delete_loop:
        cmp ecx, MAX_BOMBS
        jae .delete_loop_end
        mov ebx, ecx
        shl ebx, 2
        add ebx, _array_bombsoundchannels
        mov eax, [r15+rbx]
        mov [r15+rbx-4], eax
        inc ecx
        jmp .delete_loop
.delete_loop_end:
        pop rcx
        pop rbx
        pop rax
        ret
fill_circle:
        mov edi, eax
        mov esi, ebx
        push rdx
        mov eax, ecx
        shl eax, 1
        mov edx, 3
        sub edx, eax
        xor ebx, ebx
fc_loop:
        cmp ebx, ecx
        jg fc_loop_end
        pop rax
        push rdx
        mov edx, eax
        push rbx
        push rcx
        mov eax, edi
        sub eax, ebx
        shl eax, 16
        add ebx, edi
        add ebx, eax
        add ecx, esi
        mov eax, ecx
        shl eax, 16
        add ecx, eax
        mov eax, 38
        call paint
        pop rcx
        push rcx
        mov eax, esi
        sub eax, ecx
        mov ecx, eax
        shl eax, 16
        add ecx, eax
        mov eax, 38
        call paint
        pop rcx
        pop rbx
        push rcx
        push rbx
        mov eax, edi
        sub eax, ecx
        shl eax, 16
        add ecx, edi
        add ecx, eax
        mov eax, ebx
        mov ebx, ecx
        mov ecx, eax
        add ecx, esi
        mov eax, ecx
        shl eax, 16
        add ecx, eax
        mov eax, 38
        call paint
        pop rcx
        push rcx
        mov eax, esi
        sub eax, ecx
        mov ecx, eax
        shl eax, 16
        add ecx, eax
        mov eax, 38
        call paint
        pop rbx
        pop rcx
        mov eax, edx
        pop rdx
        push rax
        cmp edx, 0
        jge fc_loop_D_more_0
fc_loop_D_low_0:
        mov eax, ebx
        shl eax, 2
        add edx, eax
        add edx, 4
        jmp fc_loop_cmpD_end
fc_loop_D_more_0:
        mov eax, ebx
        sub eax, ecx
        shl eax, 2
        add edx, eax
        add edx, 10
        dec ecx
fc_loop_cmpD_end:
        inc ebx
        jmp fc_loop
fc_loop_end:
        pop rdx
        ret
bang_add:
        push rax
        push rbx
        push rcx
        push rdx
        shl eax, 16
        add eax, ebx
        mov ebx, _bang_array
        xor ecx, ecx
bang_add_loop:
        cmp ecx, MAX_BOMBS
        jae bang_add_loop_end
        mov edx, [r15+rbx]
        cmp edx, -1
        jne bang_add_loop_freecheck_end
        mov edx, 5*65536 + 3
        mov [r15+rbx], edx
        add ebx, 4
        mov [r15+rbx], eax
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        play 2, VOLUME_BOMBBANG
@@:
        jmp bang_add_loop_end
bang_add_loop_freecheck_end:
        add ebx, 8
        inc ecx
        jmp bang_add_loop
bang_add_loop_end:
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
bang_proc:
        mov ebx, _bang_array
        xor ecx, ecx
bang_proc_loop:
        cmp ecx, MAX_BOMBS
        jae bang_proc_loop_end
        mov edx, [r15+rbx]
        cmp edx, -1
        je bang_proc_loop_freecheck_end
        and edx, 0x0000FFFF
        cmp edx, 0
        jne bang_proc_loop_endcheck_end
        push rbx
        push rcx
        mov ecx, [r15+rbx]
        shr ecx, 16
        add ebx, 4
        mov eax, [r15+rbx]
        mov ebx, eax
        shr eax, 16
        and ebx, 0x0000FFFF
        mov edx, BACK_COLOR
        call fill_circle
        pop rcx
        pop rbx
        mov eax, -1
        mov [r15+rbx], eax
        jmp bang_proc_loop_continue
bang_proc_loop_endcheck_end:
        push rbx
        push rcx
        mov eax, [r15+rbx]
        mov edx, eax
        shr eax, 16
        mov ecx, eax
        and edx, 0x0000FFFF
        mov eax, edx
        shl eax, 3
        add eax, ecx
        shl eax, 16
        dec edx
        add eax, edx
        mov [r15+rbx], eax
        add ebx, 4
        mov eax, [r15+rbx]
        mov ebx, eax
        shr eax, 16
        and ebx, 0x0000FFFF
        mov edx, BANG_COLOR
        call fill_circle
        pop rcx
        pop rbx
bang_proc_loop_freecheck_end:
bang_proc_loop_continue:
        add ebx, 8
        inc ecx
        jmp bang_proc_loop
bang_proc_loop_end:
        ret
ackack_draw:
        mov ebx, _ackack
        xor ecx, ecx
        xor esi, esi
ackack_draw_loop:
        cmp ecx, 32
        jae ackack_draw_loop_end
        xor eax, eax
        mov ax, [r15+rbx]
        cmp eax, 1
        jne ackack_draw_continue
        push rbx
        push rcx
        mov ebx, ecx
        shl ebx, 1
        add ebx, _city
        xor eax, eax
        mov ax, [r15+rbx]
        cmp eax, 0
        jle ackack_draw_continue2
        mov esi, 1
        call ackack_bullet_start
        mov ebx, bmp_ackack
        cmp edx, 0
        je ackack_draw_no_start_bullet
        add ebx, 20*20*3
ackack_draw_no_start_bullet:
        mov edx, ecx
        shl edx, 4
        shl ecx, 2
        add edx, ecx
        add edx, CITY_OFFSET
        shl edx, 16
        mov ecx, eax
        shl eax, 4
        shl ecx, 2
        add eax, ecx
        mov ecx, WINDOW_HEIGHT-GROUNG_HEIGHT
        sub ecx, eax
        sub ecx, 20
        add edx, ecx
        mov ecx, 20*0x00010000 + 20
        mov eax, 7
        call paint
ackack_draw_continue2:
        pop rcx
        pop rbx
ackack_draw_continue:
        add ebx, 2
        inc ecx
        jmp ackack_draw_loop
ackack_draw_loop_end:
        cmp esi, 0
        jne @f
        call air_raid_warning_off
@@:
        ret
ackack_check_bombing:
        push rax
        push rbx
        push rcx
        push rdx
        mov ebx, eax
        shl ebx, 1
        push rbx
        add ebx, _ackack
        mov edx, ebx
        xor eax, eax
        mov ax, [r15+rbx]
        cmp eax, 1
        jne acb_no_bombing
        xor eax, eax
        mov [r15+rbx], ax
        call ackack_next_wave
acb_no_bombing:
        pop rbx
        add ebx, _city
        xor eax, eax
        mov ax, [r15+rbx]
        cmp eax, 0
        jg acb_no_destroy_building
        xor eax, eax
        mov [r15+rbx], ax
acb_no_destroy_building:
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
ackack_next_wave:
        push rax
        push rbx
        push rcx
        push rdx
anw_begin:
        mov ebx, _ackack
        xor ecx, ecx
        xor edx, edx
anw_loop:
        cmp ecx, 32
        jae anw_loop_end
        xor eax, eax
        mov ax, [r15+rbx]
        cmp eax, 1
        jle anw_continue
        dec eax
        mov [r15+rbx], ax
        cmp eax, 1
        jg anw_no_active_ackack
        mov edx, 1
        jmp anw_continue
anw_no_active_ackack:
        cmp edx, 1
        je anw_continue
        mov edx, 2
anw_continue:
        add ebx, 2
        inc ecx
        jmp anw_loop
anw_loop_end:
        cmp edx, 2
        je anw_begin
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
ackack_bullet_start:
        push rax
        push rbx
        push rcx
        cmp dword [r15+_flag_air_raid_warning], 1
        jne abs_no_start_bullet
        mov edx, eax
        mov ebx, ecx
        shl ebx, 2
        add ebx, _ackack_bullet
        mov eax, [r15+rbx]
        cmp eax, 0
        jne abs_no_start_bullet
        mov eax, edx
        mov ecx, eax
        shl eax, 4
        shl ecx, 2
        add eax, ecx
        mov ecx, WINDOW_HEIGHT-GROUNG_HEIGHT
        sub ecx, eax
        sub ecx, 20+BULLET_SIZE
        mov [r15+rbx], ecx
        cmp dword [r15+_flag_bomberdatabin_ok], 1
        jne @f
        play 3, VOLUME_ACKACK
@@:
        mov edx, 1
        jmp abs_end_start_bullet
abs_no_start_bullet:
        mov edx, 0
abs_end_start_bullet:
        pop rcx
        pop rbx
        pop rax
        ret
ackack_bullet_proc:
        mov ebx, _ackack_bullet
        xor ecx, ecx
abp_loop:
        cmp ecx, 32
        jae abp_loop_end
        mov eax, [r15+rbx]
        cmp eax, 0
        je abp_continue
        jl abp_low_zero
        push rbx
        push rcx
        mov ebx, ecx
        shl ebx, 4
        shl ecx, 2
        add ebx, ecx
        add ebx, CITY_OFFSET
        add ebx, 7
        mov edx, ebx
        shl ebx, 16
        add ebx, edx
        mov ecx, eax
        mov edx, ecx
        add edx, BULLET_SIZE
        shl ecx, 16
        add ecx, edx
        mov edx, BACK_COLOR
        mov eax, 38
        call paint
        add ebx, 0x00050005
        call paint
        pop rcx
        pop rbx
        push rbx
        push rcx
        mov eax, [r15+rbx]
        sub eax, ACKACK_BULLET_SPEED
        mov [r15+rbx], eax
        cmp eax, 0
        jle abp_end_draw_bullet
        call ackack_bullet_interaction_check
        cmp edx, 0
        je abp_no_bullet_interaction
        xor eax, eax
        mov [r15+rbx], eax
        jmp abp_end_draw_bullet
abp_no_bullet_interaction:
        mov ebx, ecx
        shl ebx, 4
        shl ecx, 2
        add ebx, ecx
        add ebx, CITY_OFFSET
        add ebx, 7
        mov edx, ebx
        shl ebx, 16
        add ebx, edx
        mov ecx, eax
        mov edx, ecx
        add edx, BULLET_SIZE
        shl ecx, 16
        add ecx, edx
        mov edx, 0x00000000
        mov eax, 38
        call paint
        add ebx, 0x00050005
        call paint
abp_end_draw_bullet:
        pop rcx
        pop rbx
        jmp abp_continue
abp_low_zero:
        xor eax, eax
        mov [r15+rbx], eax
abp_continue:
        add ebx, 4
        inc ecx
        jmp abp_loop
abp_loop_end:
        ret
ackack_bullet_interaction_check:
        push rax
        push rbx
        push rcx
        mov ebx, dword [r15+_plane_health]
        cmp ebx, 0
        jle abic_with_plane_no
        mov ebx, dword [r15+_plane_state]
        cmp ebx, 4
        je abic_with_plane_no
        cmp ebx, 5
        je abic_with_plane_no
        mov ebx, dword [r15+_Y_plane]
        cmp eax, ebx
        jl abic_with_plane_no
        add ebx, 20
        cmp eax, ebx
        jg abic_with_plane_no
        mov edx, ecx
        shl edx, 4
        shl ecx, 2
        add ecx, edx
        add ecx, CITY_OFFSET
        add ecx, 7
        mov ebx, dword [r15+_X_plane]
        add ebx, 32
        cmp ecx, ebx
        jg abic_with_plane_no
        mov ebx, dword [r15+_X_plane]
        add ecx, 5
        cmp ecx, ebx
        jl abic_with_plane_no
        mov ebx, dword [r15+_plane_health]
        sub ebx, 20
        mov dword [r15+_plane_health], ebx
        cmp ebx, 0
        jg abic_no_plane_crash
        mov dword [r15+_plane_health], 0
        mov eax, dword [r15+_X_plane]
        mov ebx, dword [r15+_Y_plane]
        call bang_add
        call game_over
abic_no_plane_crash:
        mov edx, 1
        jmp abic_with_plane_end
abic_with_plane_no:
        mov edx, 0
abic_with_plane_end:
        pop rcx
        pop rbx
        pop rax
        ret
ground_draw:
        mov eax, 13
        mov ebx, 0*0x00010000 + (WINDOW_WIDTH-10)
        mov ecx, (WINDOW_HEIGHT-GROUNG_HEIGHT)*0x00010000 + (GROUNG_HEIGHT-5-20)
        mov edx, GROUND_COLOR
        call paint
        mov eax, 38
        mov ebx, 0*0x00010000 + (WINDOW_WIDTH-10)
        mov ecx, (WINDOW_HEIGHT-GROUNG_HEIGHT)*0x00010000 + (WINDOW_HEIGHT-GROUNG_HEIGHT)
        mov edx, 0x000000
        call paint
        ret
city_draw:
        mov ebx, _city
        xor edx, edx
city_draw_loop:
        cmp edx, 32
        jae city_draw_loop_end
        xor eax, eax
        mov ax, [r15+rbx]
        push rbx
        push rdx
        mov ebx, bmp_tile
city_draw_loop2:
        cmp eax, 0
        jle city_draw_loop2_end
        push rax
        push rdx
        mov ecx, edx
        shl edx, 4
        shl ecx, 2
        add edx, ecx
        add edx, CITY_OFFSET
        shl edx, 16
        mov ecx, eax
        shl eax, 4
        shl ecx, 2
        add eax, ecx
        mov ecx, WINDOW_HEIGHT-GROUNG_HEIGHT
        sub ecx, eax
        add edx, ecx
        mov ecx, 20*0x00010000 + 20
        mov eax, 7
        call paint
        pop rdx
        pop rax
        dec eax
        jmp city_draw_loop2
city_draw_loop2_end:
        pop rdx
        pop rbx
        add ebx, 2
        inc edx
        jmp city_draw_loop
city_draw_loop_end:
        ret
clear_tiles:
        push rax
        push rbx
        push rcx
        push rdx
        mov ebx, eax
        shl eax, 4
        shl ebx, 2
        add eax, ebx
        add eax, CITY_OFFSET
        mov ebx, ecx
        shl ecx, 4
        shl ebx, 2
        add ecx, ebx
        mov ebx, WINDOW_HEIGHT-GROUNG_HEIGHT
        sub ebx, ecx
        mov ecx, ebx
        add ecx, 20
        mov ebx, edx
        shl edx, 4
        shl ebx, 2
        add edx, ebx
        mov ebx, WINDOW_HEIGHT-GROUNG_HEIGHT
        sub ebx, edx
        mov edx, ebx
        sub edx, 20
        sub ecx, edx
        shl edx, 16
        add ecx, edx
        shl eax, 16
        add eax, 20
        mov ebx, eax
        mov eax, 13
        mov edx, BACK_COLOR
        call paint
        pop rdx
        pop rcx
        pop rbx
        pop rax
        ret
load_level:
        mov eax, dword [r15+_level_num]
        dec eax
        shl eax, 7
        mov ebx, levels
        add ebx, eax
        mov edx, cur_level
        mov ecx, 0
load_level_loop:
        cmp ecx, 128/4
        jae load_level_loop_end
        mov eax, [r15+rbx]
        mov [r15+rdx], eax
        add ebx, 4
        add edx, 4
        inc ecx
        jmp load_level_loop
load_level_loop_end:
load_level_end:
        ret
timer_x4:
        mov eax, dword [r15+_timer_x4]
        inc eax
        mov dword [r15+_timer_x4],eax
        cmp eax, 4
        ja timer_x4_do
        jmp timer_x4_end
timer_x4_do:
        mov dword [r15+_timer_x4],0
timer_x4_end:
        ret
timer_x2:
        mov eax, dword [r15+_timer_x2]
        inc eax
        mov dword [r15+_timer_x2],eax
        cmp eax, 2
        ja timer_x2_do
        jmp timer_x2_end
timer_x2_do:
        mov dword [r15+_timer_x2],0
timer_x2_end:
        ret
draw_intro:
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-80)*65536 + 60
        mov ecx,0x80000000
        mov edx,_text_intro_title
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-200)*65536 + 120
        mov ecx,0x80000000
        mov edx,_text_intro_description1
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-60)*65536 + 200
        mov ecx,0x80000000
        mov edx,_text_intro_key_controls
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-70)*65536 + 230
        mov ecx,0x80000000
        mov edx,_text_intro_key_ctrl
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-70)*65536 + 245
        mov ecx,0x80000000
        mov edx,_text_intro_key_space
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-175)*65536 + 300
        mov ecx,0x80000000
        mov edx,_text_intro_select_level
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-25)*65536 + 320
        mov ecx,0x80000000
        mov edx,_text_intro_level_num
        call paint
        call draw_level_num
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-175)*65536 + 350
        mov ecx,0x80000000
        mov edx,_text_intro_set_volume
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-25)*65536 + 370
        mov ecx,0x80000000
        mov edx,_text_intro_volume_num
        call paint
        call draw_volume_num
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-80)*65536 + 400
        mov ecx,0x80FF0000
        mov edx,_text_intro_start_space
        call paint
        mov eax,4
        mov ebx,(WINDOW_WIDTH/2-30)*65536 + 460
        mov ecx,0x80000000
        mov edx,_text_intro_exit_key
        call paint
        ret
draw_level_num:
        mov eax, 13
        mov ebx, (WINDOW_WIDTH/2+25)*0x00010000 + 30
        mov ecx, 320*0x00010000 + 15
        mov edx, BACK_COLOR
        call paint
        mov eax, 47
        mov ebx, 0x80020000
        mov ecx, dword [r15+_level_num]
        mov edx, (WINDOW_WIDTH/2+25)*65536 + 320
        mov esi,0x00000000
        call paint
        ret
draw_volume_num:
        mov eax, 13
        mov ebx, (WINDOW_WIDTH/2+35)*0x00010000 + 30
        mov ecx, 370*0x00010000 + 15
        mov edx, BACK_COLOR
        call paint
        mov eax, 47
        mov ebx, 0x80020000
        mov ecx, dword [r15+_set_volume]
        mov edx, (WINDOW_WIDTH/2+35)*65536 + 370
        mov esi,0x00000000
        call paint
        ret
