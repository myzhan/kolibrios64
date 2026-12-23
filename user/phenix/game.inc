; Generated from programs/games/phenix by tools/gen-phenix.py.
screen_w equ 640
screen_h equ 440
cl_DarkRed equ 0x990000
cl_Orange equ 0xbbbb00
EmptyObject equ 0
BlueWarShip equ 1
GreenWarShip equ 2
Asteroid equ 3
Box equ 4
Laser equ 1
Plasma equ 2
StaticPlasma equ 3
max_particles = 400
particle_size = 20
max_objects = 100
object_size = 20
ship_img = 0
laser_img = 1
bwarship_img = 2
gwarship_img = 3
asteroid_img = 4
plasma1_img = 5
plasma2_img = 6
plasma3_img = 7
box_img = 8
virtual at state
level_wave rd 1
score rd 1
pause_on rd 1
next_wave_timer rd 1
objects_num rd 1
player_hp rd 1
shipx rd 1
shipy rd 1
laser_shoots rd 1
plasma_shoots rd 1
gships_destroyed rd 1
bships_destroyed rd 1
boxes_taken rd 1
laser_charge rd 1
plasma_charge rd 1
temp rd 1
temp2 rd 1
temp3 rd 1
event_mode rd 1
shiptype rd 1
xmoving rd 1
ymoving rd 1
xaccel rd 1
yaccel rd 1
keymap rb 128
particles rb max_particles*particle_size
objects rb max_objects*object_size
state_end = $
end virtual
levels:
dw 1, 4000
db  3, 10, 10, 0
dw 800, 2000
db  5, 3, 5, 3
dw 400, 2000
db  3, 7, 5, 3
dw 400, 800
db  3, 5, 3, 0
dw 0, 0
db  0, 0, 0, 0
dw 1, 4000
db  10, 40, 0, 8
dw 400, 4000
db  10, 10, 20, 6
dw 400, 2000
db  0, 20, 10, 2
dw 400, 400
db  10, 10, 20, 0
dw 0, 0
db  0, 0, 0, 0
dw 1, 800
db  0, 0, 5, 5
dw 500, 2000
db  4, 20, 30, 0
dw 500, 2000
db  4, 20, 0, 8
dw 500, 2000
db  10, 0, 0, 4
dw 500, 4000
db  0, 30, 0, 0
dw 400, 400
db  3, 5, 15, 0
dw 400, 400
db  0, 0, 10, 0
dw 0, -1
db  0, 0, 0, 0
img_offset:
dd box_img,asteroid_img,gwarship_img,bwarship_img
dd plasma1_img,laser_img,ship_img
helptext:
db 'Phoenix - player ship',0
db 'Controls:',0
db 'Left or Right Arrows for move ship, P - button for pause',0
db 0
db 'Laser gun',0
db 'Recharge fast, speed fast. Projectile speed is medium',0
db 'Press Space button for shoot',0
db 0
db 'Plasma gun',0
db 'Recharge slow, reload fast. Projectile speed is fast',0
db 'Press Up button for shoot or Down button for make Nuke',0
db 0
db 'Blue warship',0
db 'Moving speed is fast',0
db 'Armed with plasma bombs',0
db 0
db 'Green warship',0
db 'Moving speed is medium',0
db 'Armed with laser gun',0
db 0
db 'Asteroid',0
db 'Is not destructable dangeros object!',0
db 'Collision with asteroid damage ship to much',0
db 0
db 'Repear Box',0
db 'Shield pack. Shield +5, Score +30',0
db 'Take on board for shield level up!',0
db 0,0,0
db 'Developed by Pavlushin Evgeni 2004',0
draw_main_window:
        banner 160,160,'Phoenix',cl_Red,8
        draw_button 3,300,320,60,14,'START',5,cl_DarkRed,cl_Yellow
        draw_button 4,300,340,60,14,'HELP',4,cl_DarkRed,cl_Yellow
        draw_button 2,300,360,60,14,'EXIT',4,cl_DarkRed,cl_Yellow
        ret
draw_end_level_window:
        draw_frect 170,130,300,190,cl_Grey
        banner 280,150,'LEVEL COMPLETE',cl_Black,1
        draw_button 2,180,300,80,14,'EXIT',4,cl_DarkRed,cl_Black
        draw_button 5,280,300,80,14,'<MENU>',6,cl_DarkRed,cl_Black
        draw_button 6,380,300,80,14,'NEXT >',6,cl_DarkRed,cl_Black
        icon 180,170,bwarship_img
        draw_number [bships_destroyed],240,185,cl_Blue,3*65536
        icon 180,210,gwarship_img
        draw_number [gships_destroyed],240,225,cl_Green,3*65536
        icon 180,250,box_img
        draw_number [boxes_taken],240,265,cl_Orange,3*65536
        ret
restart_lev:
        mov dword [next_wave_timer],0
prevpart:
        call get_wave_info_offset
        xor eax,eax
        mov ax,[rbp]
        dec eax
        jz reset_all_varibles_and_restart_level
        dec dword [level_wave]
        jmp prevpart
draw_game_over_window:
        draw_frect 170,160,300,120,cl_Grey
        banner 292,200,'GAME OVER',cl_Black,1
        draw_button 2,180,260,80,14,'EXIT',4,cl_DarkRed,cl_Black
        draw_button 5,280,260,80,14,'MENU',4,cl_DarkRed,cl_Black
        draw_button 7,380,260,80,14,'RESTART',7,cl_DarkRed,cl_Black
        ret
next_level:
        mov dword [next_wave_timer],0
        inc dword [level_wave]
start_game:
reset_all_varibles_and_restart_level:
        mov eax,0
        cld
        lea rdi,[particles]
        mov ecx,max_particles*particle_size/4
        rep stosd
        lea rdi,[objects]
        mov ecx,max_objects*object_size/4
        rep stosd
        call release_keys
        mov dword [player_hp],100
        mov dword [shipx],screen_w/2-16
        mov dword [shipy],screen_h-40
        mov dword [laser_shoots],1000
        mov dword [plasma_shoots],500
        xor eax,eax
        mov dword [boxes_taken],eax
        mov dword [gships_destroyed],eax
        mov dword [bships_destroyed],eax
        mov dword [laser_charge],eax
        mov dword [plasma_charge],eax
        jmp set_game_window
draw_game_window:
        xor eax,eax
        cmp dword [pause_on],eax
        je no_pause
        ret
no_pause:
        cmp dword [player_hp],eax
        jl set_game_over_window_from_call
        cmp dword [laser_charge],eax
        je no_dec_laser_charge
        dec dword [laser_charge]
no_dec_laser_charge:
        cmp dword [plasma_charge],eax
        je no_dec_plasma_charge
        dec dword [plasma_charge]
no_dec_plasma_charge:
        inc dword [next_wave_timer]
        call get_wave_info_offset
        mov ax,[rbp]
        cwde
        cmp dword [next_wave_timer],eax
        jne no_next_wave
add_new_wave_of_objects:
        mov cl,[rbp+4+0]
        mov ch,GreenWarShip
        mov ebx,0x09040302
        call add_objects
        mov cl,[rbp+4+1]
        mov ch,BlueWarShip
        mov ebx,0x03010306
        call add_objects
        mov cl,[rbp+4+2]
        mov ch,Asteroid
        mov ebx,0x05020502
        call add_objects
        mov cl,[rbp+4+3]
        mov ch,Box
        mov ebx,0x05020401
        call add_objects
        mov dword [next_wave_timer],0
        inc dword [level_wave]
no_next_wave:
        xor eax,eax
        mov dword [objects_num],eax
        array_processing objects,endtest
        xor eax,eax
        cmp dword [objects_num],eax
        jnz level_not_complete
        call get_wave_info_offset
        mov ax,[rbp+2]
        cwde
        xor ebx,ebx
        cmp eax,ebx
        je set_end_level_window_from_call
        dec ebx
        cmp eax,ebx
        je set_final_screen_window_from_call
level_not_complete:
no_end_lev:
        cmp byte [keymap+key_Right],0
        je no_key_right
        add dword [shipx],6
no_key_right:
        cmp byte [keymap+key_Left],0
        je no_key_left
        sub dword [shipx],6
no_key_left:
        cmp byte [keymap+key_Space],0
        je no_key_lshoot
        call try_to_make_laser_shoot
no_key_lshoot:
        cmp byte [keymap+key_Up],0
        je no_key_pshoot
        call try_to_make_plasma_shoot
no_key_pshoot:
        cmp byte [keymap+key_Down],0
        je no_key_pnuke
        call try_to_make_plasma_nuke
no_key_pnuke:
        cmp dword [shipx],5
        jnl @f
        mov dword [shipx],5
@@:
        cmp dword [shipx],screen_w-32-5
        jng @f
        mov dword [shipx],screen_w-32-5
@@:
        call clear_field
        call collide_all
        array_processing objects,move_objects
        array_processing particles,move_particles
        array_processing particles,remove_outofscr_particles
        array_processing objects,player_and_objects_collision_handling
        array_processing particles,player_and_particles_collision_handling
        array_processing objects,draw_objects
        array_processing particles,draw_particles
        draw_sprite ship_img,[shipx],[shipy]
        draw_frect 150,5,64,5,cl_Black
        mov eax,[plasma_charge]
        sub eax,256
        neg eax
        shr eax,2
        draw_frect 150,5,eax,5,cl_Cyan
        draw_frect 150,12,64,5,cl_Black
        mov eax,[laser_charge]
        sub eax,8
        neg eax
        shl eax,3
        draw_frect 150,12,eax,5,cl_Yellow
        draw_frect 220,2,6*5+2 ,9,cl_Grey
        draw_number [plasma_shoots],221,3,cl_Cyan,5*65536
        draw_frect 220,11,6*5+2 ,9,cl_Grey
        draw_number [laser_shoots],221,12,cl_Yellow,5*65536
        draw_frect 280,6,6*5+2 ,9,cl_Grey
        draw_number [gships_destroyed],281,7,cl_Green,5*65536
        draw_frect 320,6,6*5+2 ,9,cl_Grey
        draw_number [bships_destroyed],321,7,cl_Blue,5*65536
        draw_frect 360,6,6*5+2 ,9,cl_Grey
        draw_number [boxes_taken],361,7,0xffaa00,5*65536
        draw_frect 400,2,6*5+2 ,9,cl_Grey
        draw_number [objects_num],401,2,cl_Lime,5*65536
        draw_frect 400,11,6*5+2 ,9,cl_Grey
        draw_number [player_hp],401,12,cl_Red,5*65536
        draw_frect 450,11,6*5+2 ,9,cl_Grey
        draw_number [score],451,12,cl_Yellow,5*65536
        ret
endtest:
        xor eax,eax
        cmp dword [rdi+8],eax
        je is_free
        inc dword [objects_num]
is_free:
        ret
get_wave_info_offset:
        mov ebp,[level_wave]
        shl ebp,3
        lea rax,[levels]
        add rbp,rax
        ret
draw_final_screen_window:
        logo_font_size equ 5
        logo_x = 5+(screen_w/2)-(6*logo_font_size*8/2)
        logo_y = screen_h/16*5
        call clear_field
        draw_sprite ship_img,(screen_w/2)-16,220
        array_processing particles,draw_particles
        array_processing particles,move_particles
        array_processing particles,remove_outofscr_particles
try_to_make_firework:
        inc dword [next_wave_timer]
        cmp dword [next_wave_timer],30
        jna no_firework
        mov dword [next_wave_timer],0
        random screen_w-60,eax
        mov ebx,eax
        random screen_h-60,eax
        mov edx,eax
        mov ecx,8
next_star:
        find_free particles
        jc close_app
        mov dword [rdi],ebx
        mov dword [rdi+4],edx
        mov dword [rdi+8],3
rerand:
        random 5,eax
        sub eax,2
        jz rerand
        mov dword [rdi+12],eax
rerand2:
        random 7,eax
        sub eax,3
        jz rerand2
        mov dword [rdi+16],eax
        dec ecx
        jnz next_star
no_firework:
        ret
add_objects:
        xor eax,eax
        mov al,ch
        mov dword [shiptype],eax
        mov al,bl
        mov dword [yaccel],eax
        mov al,bh
        mov dword [ymoving],eax
        shr ebx,16
        mov al,bl
        mov dword [xaccel],eax
        mov al,bh
        mov dword [xmoving],eax
next_ship:
        cmp cl,0
        je no_ships
        push rcx
        push rbp
        find_free objects
        jc close_app
        mov eax,[shiptype]
        mov dword [rdi+8],eax
        random screen_w-32,eax
        mov dword [rdi],eax
        pop rbp
        mov ax,[rbp+2]
        cwde
        random eax,eax
        neg eax
        mov dword [rdi+4],eax
        random [xmoving],eax
        sub eax,[xaccel]
        mov dword [rdi+12],eax
        random [ymoving],eax
        add eax,[yaccel]
        mov dword [rdi+16],eax
        pop rcx
        dec cl
        jnz next_ship
no_ships:
        ret
find_empty_object:
        cmp dword [rdi+8],0
        je is_finded
        stc
        ret
is_finded:
        clc
        ret
draw_particles:
        mov ecx,[rdi+8]
        cmp ecx,0
        je return
        mov eax,laser_img
        cmp ecx,Laser
        je draw_space_object
        mov eax,plasma2_img
        cmp ecx,StaticPlasma
        je draw_space_object
        random 3,ebx
        mov eax,plasma1_img
        dec ebx
        jz draw_space_object
        mov eax,plasma2_img
        dec ebx
        jz draw_space_object
        mov eax,plasma3_img
        jmp draw_space_object
draw_objects:
        mov ecx,[rdi+8]
        cmp ecx,0
        je return
        cmp ecx,(ot_end-object_type)/4+1
        jae return
        mov edx,[rdi+4]
        cmp edx,screen_h-40
        jg return
        cmp edx,0
        jl return
        lea rax,[object_type-4]
        mov eax,[rax+rcx*4]
draw_space_object:
        draw_sprite eax,dword [rdi],[rdi+4]
return:
        ret
        object_type: dd bwarship_img,gwarship_img,asteroid_img,box_img
ot_end:
move_particles:
        xor eax,eax
        cmp dword [rdi+8],eax
        je this_is_empty_particle
move_particle:
        mov eax,[rdi+12]
        add dword [rdi],eax
        mov eax,[rdi+16]
        add dword [rdi+4],eax
this_is_empty_particle:
        ret
move_objects:
        xor eax,eax
        cmp dword [rdi+8],eax
        je object_is_empty
        mov eax,[rdi+12]
        add dword [rdi],eax
        mov eax,[rdi+16]
        add dword [rdi+4],eax
        mov eax,screen_w-32
        cmp dword [rdi],eax
        jng right_side_ok
        mov dword [rdi],eax
        neg dword [rdi+12]
        jmp left_side_ok
right_side_ok:
        xor eax,eax
        cmp dword [rdi],eax
        jnl left_side_ok
        mov dword [rdi],eax
        neg dword [rdi+12]
left_side_ok:
        cmp dword [rdi+4],screen_h
        jng y_ok
        mov dword [rdi+8],0
        ret
y_ok:
        cmp dword [rdi+8],GreenWarShip
        jne no_grs
        mov eax,dword [rdi+4]
        cmp eax,100
        jna no_grs
        cmp eax,103
        jna grs
        cmp eax,200
        jna no_grs
        cmp eax,203
        jna grs
        cmp eax,300
        jna no_grs
        cmp eax,303
        ja no_grs
grs:
        neg dword [rdi+12]
        mov r14,rdi
        find_free particles
        jc close_app
        mov rsi,r14
        mov dword [rdi+8],1
        mov dword [rdi+12],0
        mov dword [rdi+16],10
        jmp set_particle_position
no_grs:
        cmp dword [rdi+8],BlueWarShip
        jne no_bls
        mov ecx,dword [rdi+4]
        cmp ecx,50
        jna no_bls
        cmp ecx,64
        jna bls
        cmp ecx,100
        jna no_bls
        cmp ecx,114
        jna bls
        cmp ecx,150
        jna no_bls
        cmp ecx,164
        ja no_bls
bls:
        mov r14,rdi
        find_free particles
        jc close_app
        mov rsi,r14
        mov dword [rdi+8],2
        mov dword [rdi+12],0
        mov dword [rdi+16],5
set_particle_position:
        mov eax,[rsi]
        mov dword [rdi],eax
        mov eax,[rsi+4]
        mov dword [rdi+4],eax
no_bls:
object_is_empty:
        ret
remove_outofscr_particles:
        cmp dword [rdi+4],40
        jl del
        cmp dword [rdi+4],screen_h-40
        jg del
        cmp dword [rdi],0
        jl del
        cmp dword [rdi],screen_w-32
        jg del
        ret
del:
        xor eax,eax
        mov dword [rdi+8],eax
not_del:
        ret
objects_and_particles_hit_handling:
        xor eax,eax
        cmp dword [rsi+8],eax
        je no_hit
        cmp dword [rdi+8],eax
        je no_hit
        cmp dword [rsi+16],eax
        jg no_hit
        mov eax,[rsi]
        shl eax,16
        mov ax,word [rsi+4]
        mov ebx,32*65536+32
        mov ecx,[rdi]
        shl ecx,16
        mov cx,word [rdi+4]
        mov edx,32*65536+32
        call collide
        jnc no_hit
        cmp dword [rdi+8],GreenWarShip
        jne not_grship
        inc dword [gships_destroyed]
        add dword [score],30
        jmp remove_object_and_particle
not_grship:
        cmp dword [rdi+8],BlueWarShip
        jne not_blship
        inc dword [bships_destroyed]
        add dword [score],20
        jmp remove_object_and_particle
not_blship:
        cmp dword [rdi+8],Asteroid
        jne not_asteroid
        cmp dword [rdi+16],1
        je remove_only_particle
        dec dword [rdi+16]
        jmp remove_only_particle
not_asteroid:
remove_object_and_particle:
        mov dword [rdi+8],0
remove_only_particle:
        mov dword [rsi+8],0
no_hit:
        ret
player_and_objects_collision_handling:
        cmp dword [rdi+8],0
        je no_obj_cr
        mov eax,[shipx]
        shl eax,16
        mov ax,word [shipy]
        mov ebx,32*65536+32
        mov ecx,[rdi]
        shl ecx,16
        mov cx,word [rdi+4]
        mov edx,32*65536+32
        call collide
        jnc no_obj_cr
        cmp dword [rdi+8],Box
        jne no_fbox
        add dword [player_hp],5
        add dword [score],50
        mov dword [rdi+8],0
        inc dword [boxes_taken]
        ret
no_fbox:
        sub dword [player_hp],16
        mov dword [rdi+8],0
no_obj_cr:
        ret
player_and_particles_collision_handling:
        xor eax,eax
        cmp dword [rdi+8],eax
        je no_gobj_cr
        cmp dword [rdi+16],eax
        jl no_gobj_cr
        mov eax,[shipx]
        shl eax,16
        mov ax,word [shipy]
        mov ebx,32*65536+32
        mov ecx,[rdi]
        shl ecx,16
        mov cx,word [rdi+4]
        mov edx,32*65536+32
        call collide
        jnc no_gobj_cr
        sub dword [player_hp],4
        mov dword [rdi+8],0
no_gobj_cr:
        ret
try_to_make_laser_shoot:
        cmp dword [laser_charge],0
        jne no_laser_shoot
        cmp dword [laser_shoots],0
        je no_laser_shoot
        find_free particles
        jc close_app
        mov eax,[shipx]
        mov dword [rdi],eax
        mov eax,[shipy]
        mov dword [rdi+4],eax
        mov dword [rdi+8],1
        mov dword [rdi+12],0
        mov dword [rdi+16],-12
        mov dword [laser_charge],8
        dec dword [laser_shoots]
no_laser_shoot:
        ret
try_to_make_plasma_shoot:
        cmp dword [plasma_charge],256-16
        jae no_plasma_shoot
        cmp dword [plasma_shoots],0
        je no_plasma_shoot
        find_free particles
        jc close_app
        mov eax,[shipx]
        mov dword [rdi],eax
        mov eax,[shipy]
        mov dword [rdi+4],eax
        mov dword [rdi+8],2
        mov dword [rdi+12],0
        mov dword [rdi+16],-8
        dec dword [plasma_shoots]
        add dword [plasma_charge],8
        cmp dword [plasma_charge],256
        jna no_plasma_shoot
        mov dword [plasma_charge],256
no_plasma_shoot:
        ret
try_to_make_plasma_nuke:
        xor eax,eax
        cmp dword [plasma_charge],eax
        jne no_plasma_nuke
        cmp dword [plasma_shoots],eax
        je no_plasma_nuke
        mov eax,[shipy]
        mov dword [temp3],eax
        mov dword [temp2],5
loopx2:
        mov dword [temp],10
loopx:
        find_free particles
        jc close_app
        random 25,eax
        mov ebp,eax
        sub ebp,12
        add ebp,[shipx]
        mov dword [rdi],ebp
        shr eax,3
        random eax,eax
        neg eax
        add eax,[temp3]
        mov dword [rdi+4],eax
        mov dword [rdi+8],2
        random 5,eax
        sub eax,2
        mov dword [rdi+12],eax
        random 7,eax
        sub eax,8
        mov dword [rdi+16],eax
        dec dword [temp]
        jnz loopx
        sub dword [temp3],30
        dec dword [temp2]
        jnz loopx2
        mov dword [plasma_charge],256
        sub dword [plasma_shoots],50
no_plasma_nuke:
        ret
