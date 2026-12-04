; Generated native x86-64 assembly.
        align 2
_ZN11hiScoreHeroC2Ev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZN11hiScoreHero9ClearNameEv
        and dword[rbx + 12], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2
_ZN7MCArrayIPhED2Ev:
        push rbp
        mov rbp, rsp
        lea rax, [_ZTV7MCArrayIPhE+16]
        mov qword[rdi], rax
        and qword[rdi + 16], 0
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je xonix_LBB1_1
        pop rbp
        jmp _ZdlPv
xonix_LBB1_1:
        pop rbp
        ret
__dtor_fillList:
        push rbp
        mov rbp, rsp
        lea rdi, [fillList]
        pop rbp
        jmp _ZN7MCArrayIPhED2Ev
        align 16
atexit:
        movsxd rcx, dword[_ZL10hook_count]
        mov eax, -1
        cmp rcx, 16
        je xonix_LBB3_2
        lea eax, [rcx + 1]
        mov dword[_ZL10hook_count], eax
        lea rax, [_ZL10exit_hooks]
        mov qword[rax + 8*rcx], rdi
        xor eax, eax
xonix_LBB3_2:
        ret
        align 2
_ZN7MCArrayI8sMapDiffED2Ev:
        push rbp
        mov rbp, rsp
        lea rax, [_ZTV7MCArrayI8sMapDiffE+16]
        mov qword[rdi], rax
        and qword[rdi + 16], 0
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je xonix_LBB4_1
        pop rbp
        jmp _ZdlPv
xonix_LBB4_1:
        pop rbp
        ret
__dtor_mapDiffList:
        push rbp
        mov rbp, rsp
        lea rdi, [mapDiffList]
        pop rbp
        jmp _ZN7MCArrayI8sMapDiffED2Ev
__dtor_sTrackList:
        push rbp
        mov rbp, rsp
        lea rdi, [sTrackList]
        pop rbp
        jmp _ZN7MCArrayIPhED2Ev
        align 2
_ZN10CWallEnemy4MoveEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov rcx, qword[rdi + 8]
        mov rax, rcx
        sub rax, qword[worldMap]
        movsxd rsi, dword[mapSizeX]
        cqo
        idiv rsi
        test rdx, rdx
        jne xonix_LBB7_3
        mov edi, dword[rbx + 16]
        test edi, edi
        jns xonix_LBB7_3
        neg edi
        mov dword[rbx + 16], edi
xonix_LBB7_3:
        dec esi
        cmp esi, edx
        jne xonix_LBB7_6
        mov edx, dword[rbx + 16]
        test edx, edx
        jle xonix_LBB7_6
        neg edx
        mov dword[rbx + 16], edx
xonix_LBB7_6:
        test eax, eax
        jne xonix_LBB7_9
        mov edx, dword[rbx + 20]
        test edx, edx
        jns xonix_LBB7_9
        neg edx
        mov dword[rbx + 20], edx
xonix_LBB7_9:
        mov edx, dword[mapSizeY]
        dec edx
        cmp edx, eax
        sete dl
        mov eax, dword[rbx + 20]
        test eax, eax
        setg sil
        and sil, dl
        cmp sil, 1
        jne xonix_LBB7_11
        neg eax
        mov dword[rbx + 20], eax
xonix_LBB7_11:
        mov edx, dword[rbx + 16]
        lea esi, [rax + rdx]
        movsxd r12, esi
        movzx esi, byte[rcx + r12]
        cmp esi, 10
        ja xonix_LBB7_38
        mov edi, 1577
        bt edi, esi
        jae xonix_LBB7_13
xonix_LBB7_16:
        mov esi, eax
        sub esi, edx
        movsxd rsi, esi
        movzx edi, byte[rcx + rsi]
        xor esi, esi
        cmp edi, 10
        ja xonix_LBB7_19
        mov r8d, 1577
        bt r8d, edi
        jae xonix_LBB7_19
        mov sil, 1
xonix_LBB7_19:
        movsxd rdi, edx
        movsxd r8, eax
        movzx r8d, byte[rcx + r8]
        cmp r8d, 10
        ja xonix_LBB7_22
        mov r9d, 1577
        bt r9d, r8d
        jae xonix_LBB7_22
        or sil, 2
xonix_LBB7_22:
        movzx edi, byte[rcx + rdi]
        cmp edi, 10
        ja xonix_LBB7_25
        mov r8d, 1577
        bt r8d, edi
        jae xonix_LBB7_25
        or sil, 4
xonix_LBB7_25:
        mov edi, edx
        sub edi, eax
        movsxd rdi, edi
        movzx edi, byte[rcx + rdi]
        cmp edi, 10
        ja xonix_LBB7_28
        mov r8d, 1577
        bt r8d, edi
        jae xonix_LBB7_28
        or sil, 8
xonix_LBB7_28:
        movzx esi, sil
        lea edi, [rsi - 2]
        cmp edi, 2
        jb xonix_LBB7_33
        cmp esi, 4
        je xonix_LBB7_31
        cmp esi, 12
        jne xonix_LBB7_32
xonix_LBB7_31:
        neg edx
        mov dword[rbx + 16], edx
        jmp xonix_LBB7_34
xonix_LBB7_13:
        cmp esi, 1
        jne xonix_LBB7_38
        cmp dword[sTrackList+16], 0
        jg xonix_LBB7_16
        mov al, 1
        jmp xonix_LBB7_40
xonix_LBB7_32:
        neg edx
        mov dword[rbx + 16], edx
xonix_LBB7_33:
        neg eax
        mov dword[rbx + 20], eax
xonix_LBB7_34:
        add eax, edx
        movsxd r12, eax
        movzx eax, byte[rcx + r12]
        cmp eax, 10
        ja xonix_LBB7_38
        mov edx, 1577
        bt edx, eax
        jb xonix_LBB7_39
        cmp eax, 1
        jne xonix_LBB7_38
        cmp dword[sTrackList+16], 0
        setle al
        jmp xonix_LBB7_40
xonix_LBB7_38:
        add r12, rcx
        lea r14, [rbp - 48]
        mov qword[r14], rcx
        mov byte[r14 + 8], 4
        lea r15, [mapDiffList]
        mov rdi, r15
        mov rsi, r14
        call _ZN8CMapDiff3AddERK8sMapDiff
        mov qword[rbx + 8], r12
        mov qword[r14], r12
        mov byte[r14 + 8], 2
        lea rsi, [rbp - 48]
        mov rdi, r15
        call _ZN8CMapDiff3AddERK8sMapDiff
xonix_LBB7_39:
        xor eax, eax
xonix_LBB7_40:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2
_ZN8CMapDiff3AddERK8sMapDiff:
        push rbp
        mov rbp, rsp
        mov al, byte[rsi + 8]
        mov rcx, qword[rsi]
        mov byte[rcx], al
        pop rbp
        jmp _ZN7MCArrayI8sMapDiffE3AddERKS0_
        align 2
_ZN11CSpaceEnemy4MoveEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov edi, dword[sTrackList+16]
        test edi, edi
        setg al
        mov rcx, qword[rbx + 8]
        mov edx, dword[rbx + 16]
        mov esi, dword[rbx + 20]
        lea r8d, [rsi + rdx]
        movsxd r12, r8d
        movzx r8d, byte[rcx + r12]
        cmp r8d, 10
        ja xonix_LBB9_4
        mov r9d, 1940
        bt r9d, r8d
        jae xonix_LBB9_2
xonix_LBB9_7:
        movsxd r9, esi
        mov r8d, r9d
        sub r8d, edx
        movsxd r8, r8d
        movzx r10d, byte[rcx + r8]
        cmp r10d, 10
        ja xonix_LBB9_9
        mov r8d, 1940
        bt r8d, r10d
        jae xonix_LBB9_9
xonix_LBB9_11:
        mov r8b, 1
xonix_LBB9_12:
        movsxd r10, edx
        movzx r9d, byte[rcx + r9]
        cmp r9d, 10
        ja xonix_LBB9_14
        mov r11d, 1940
        bt r11d, r9d
        jae xonix_LBB9_14
xonix_LBB9_16:
        or r8b, 2
xonix_LBB9_17:
        movzx r9d, byte[rcx + r10]
        cmp r9d, 10
        ja xonix_LBB9_19
        mov r10d, 1940
        bt r10d, r9d
        jae xonix_LBB9_19
xonix_LBB9_21:
        or r8b, 4
xonix_LBB9_22:
        mov r9d, edx
        sub r9d, esi
        movsxd r9, r9d
        movzx r9d, byte[rcx + r9]
        cmp r9d, 10
        ja xonix_LBB9_24
        mov r10d, 1940
        bt r10d, r9d
        jae xonix_LBB9_24
xonix_LBB9_26:
        or r8b, 8
xonix_LBB9_27:
        movzx edi, r8b
        lea r8d, [rdi - 2]
        cmp r8d, 2
        jb xonix_LBB9_32
        cmp edi, 4
        je xonix_LBB9_30
        cmp edi, 12
        jne xonix_LBB9_31
xonix_LBB9_30:
        neg edx
        mov dword[rbx + 16], edx
        jmp xonix_LBB9_33
xonix_LBB9_2:
        cmp r8d, 1
        je xonix_LBB9_6
        mov al, 1
        cmp r8d, 5
        jne xonix_LBB9_4
        jmp xonix_LBB9_38
xonix_LBB9_31:
        neg edx
        mov dword[rbx + 16], edx
xonix_LBB9_32:
        neg esi
        mov dword[rbx + 20], esi
xonix_LBB9_33:
        add esi, edx
        movsxd r12, esi
        movzx edx, byte[rcx + r12]
        cmp edx, 10
        ja xonix_LBB9_4
        mov esi, 1940
        bt esi, edx
        jb xonix_LBB9_5
        cmp edx, 1
        je xonix_LBB9_38
        cmp edx, 5
        je xonix_LBB9_37
xonix_LBB9_4:
        add r12, rcx
        lea r14, [rbp - 48]
        mov qword[r14], rcx
        mov byte[r14 + 8], 0
        lea r15, [mapDiffList]
        mov rdi, r15
        mov rsi, r14
        call _ZN8CMapDiff3AddERK8sMapDiff
        mov qword[rbx + 8], r12
        mov qword[r14], r12
        mov byte[r14 + 8], 3
        lea rsi, [rbp - 48]
        mov rdi, r15
        call _ZN8CMapDiff3AddERK8sMapDiff
xonix_LBB9_5:
        xor eax, eax
xonix_LBB9_38:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
xonix_LBB9_6:
        test edi, edi
        jle xonix_LBB9_7
xonix_LBB9_37:
        mov al, 1
        jmp xonix_LBB9_38
xonix_LBB9_9:
        xor r8d, r8d
        test edi, edi
        jg xonix_LBB9_12
        cmp r10b, 1
        je xonix_LBB9_11
        jmp xonix_LBB9_12
xonix_LBB9_14:
        test edi, edi
        jg xonix_LBB9_17
        cmp r9b, 1
        je xonix_LBB9_16
        jmp xonix_LBB9_17
xonix_LBB9_19:
        test edi, edi
        jg xonix_LBB9_22
        cmp r9b, 1
        je xonix_LBB9_21
        jmp xonix_LBB9_22
xonix_LBB9_24:
        test edi, edi
        jg xonix_LBB9_27
        cmp r9b, 1
        je xonix_LBB9_26
        jmp xonix_LBB9_27
        align 2
_ZN7MCArrayIP13CGenericEnemyED2Ev:
        push rbp
        mov rbp, rsp
        lea rax, [_ZTV7MCArrayIP13CGenericEnemyE+16]
        mov qword[rdi], rax
        and qword[rdi + 16], 0
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je xonix_LBB10_1
        pop rbp
        jmp _ZdlPv
xonix_LBB10_1:
        pop rbp
        ret
__dtor_mapEnemies:
        push rbp
        mov rbp, rsp
        lea rdi, [mapEnemies]
        pop rbp
        jmp _ZN7MCArrayIP13CGenericEnemyED2Ev
_Z9xonixFreev:
        push rbp
        mov rbp, rsp
        call _Z13clearWorldMapv
        mov rdi, qword[flipMapPtr]
        test rdi, rdi
        je xonix_LBB12_2
        call _ZdlPv
        and qword[flipMapPtr], 0
xonix_LBB12_2:
        pop rbp
        ret
_Z13clearWorldMapv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[sTrackList+16], 0
        and dword[fillList+16], 0
        and dword[mapDiffList+16], 0
        mov ebx, dword[mapEnemies+16]
        xor r14d, r14d
        test ebx, ebx
        cmovle ebx, r14d
xonix_LBB13_1:
        cmp rbx, r14
        je xonix_LBB13_5
        mov rax, qword[mapEnemies+8]
        mov rdi, qword[rax + 8*r14]
        test rdi, rdi
        je xonix_LBB13_4
        mov rax, qword[rdi]
        call qword[rax + 8]
xonix_LBB13_4:
        inc r14
        jmp xonix_LBB13_1
xonix_LBB13_5:
        and dword[mapEnemies+16], 0
        mov rdi, qword[worldMap]
        test rdi, rdi
        je xonix_LBB13_7
        call _ZdlPv
        and qword[worldMap], 0
xonix_LBB13_7:
        pop rbx
        pop r14
        pop rbp
        ret
_ZdaPv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
_Z17checkAndSetBonus2v:
        cmp byte[bonus2Set], 0
        jne xonix_LBB15_8
        push rbp
        mov rbp, rsp
        sub rsp, 16
        call _Z7rtlRandv
        cmp eax, 1073741823
        ja xonix_LBB15_7
        cmp dword[lifeCount], 2
        jg xonix_LBB15_7
        call _Z19GetCompletePercentsv
        cmp eax, 51
        jl xonix_LBB15_7
        mov byte[bonus2Set], 1
xonix_LBB15_5:
        call _Z7rtlRandv
        mov ecx, dword[mapSizeY]
        imul ecx, dword[mapSizeX]
        xor edx, edx
        div ecx
        mov rax, qword[worldMap]
        cmp byte[rax + rdx], 4
        jne xonix_LBB15_5
        add rax, rdx
        lea rsi, [rbp - 16]
        mov qword[rsi], rax
        mov byte[rsi + 8], 8
        lea rdi, [mapDiffList]
        call _ZN8CMapDiff3AddERK8sMapDiff
xonix_LBB15_7:
        add rsp, 16
        pop rbp
xonix_LBB15_8:
        ret
_Z7rtlRandv:
        push rbp
        mov rbp, rsp
        push 32
        pop rcx
        mov eax, dword[_ZL4seed]
xonix_LBB16_1:
        sub ecx, 1
        jb xonix_LBB16_2
        mov edx, eax
        and edx, -2147481738
        mov esi, edx
        shr esi, 8
        mov edi, edx
        shr edi, 24
        or edi, esi
        xor esi, esi
        xor dl, dil
        setnp sil
        lea eax, [rsi + 2*rax]
        jmp xonix_LBB16_1
xonix_LBB16_2:
        mov dword[_ZL4seed], eax
        pop rbp
        ret
_Z19GetCompletePercentsv:
        push rbp
        mov rbp, rsp
        mov eax, dword[levelFillCount]
        mov ecx, dword[levelFillEdge]
        cmp ecx, eax
        jge xonix_LBB17_1
        mov edx, dword[mapSizeX]
        add edx, -4
        mov esi, dword[mapSizeY]
        add esi, -4
        imul esi, edx
        mov edi, esi
        sub edi, ecx
        sub esi, eax
        imul eax, esi, 100
        cdq
        idiv edi
        jmp xonix_LBB17_3
xonix_LBB17_1:
        push 100
        pop rax
xonix_LBB17_3:
        pop rbp
        ret
_Z10ChangeHerov:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[bonus1Count], 0
        setg al
        lea ecx, [8*rax + 1]
        lea eax, [rax + 4*rax]
        add eax, 5
        mov dword[currentHero], ecx
        mov dword[currentTrack], eax
        pop rbp
        ret
_Z17checkAndSetBonus1v:
        cmp byte[bonus1Set], 0
        jne xonix_LBB19_8
        push rbp
        mov rbp, rsp
        sub rsp, 16
        call _Z7rtlRandv
        cmp eax, -2147483647
        jb xonix_LBB19_7
        cmp dword[lifeCount], 1
        jg xonix_LBB19_7
        call _Z19GetCompletePercentsv
        cmp eax, 76
        jl xonix_LBB19_7
        mov byte[bonus1Set], 1
xonix_LBB19_5:
        call _Z7rtlRandv
        mov ecx, dword[mapSizeY]
        imul ecx, dword[mapSizeX]
        xor edx, edx
        div ecx
        mov rax, qword[worldMap]
        cmp byte[rax + rdx], 4
        jne xonix_LBB19_5
        add rax, rdx
        lea rsi, [rbp - 16]
        mov qword[rsi], rax
        mov byte[rsi + 8], 7
        lea rdi, [mapDiffList]
        call _ZN8CMapDiff3AddERK8sMapDiff
xonix_LBB19_7:
        add rsp, 16
        pop rbp
xonix_LBB19_8:
        ret
_Z13CreateFlipMapv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov edx, dword[_ZZ13CreateFlipMapvE12lastMapSizeX]
        mov eax, dword[mapSizeX]
        mov ecx, dword[mapSizeY]
        push 4
        pop r14
        cmp edx, eax
        jne xonix_LBB20_2
        cmp dword[_ZZ13CreateFlipMapvE12lastMapSizeY], ecx
        jne xonix_LBB20_2
        cmp qword[flipMapPtr], 0
        mov eax, edx
        je xonix_LBB20_4
xonix_LBB20_10:
        xor r15d, r15d
xonix_LBB20_11:
        imul ecx, edx
        mov eax, ecx
        cdq
        idiv r14d
        cmp r15d, eax
        jge xonix_LBB20_13
        call _Z7rtlRandv
        mov ecx, eax
        mov eax, dword[mapSizeY]
        imul eax, dword[mapSizeX]
        cdq
        idiv r14d
        mov esi, eax
        mov eax, ecx
        xor edx, edx
        div esi
        mov ebx, edx
        call _Z7rtlRandv
        mov ecx, dword[mapSizeY]
        imul ecx, dword[mapSizeX]
        mov esi, eax
        mov eax, ecx
        cdq
        idiv r14d
        mov ecx, eax
        mov eax, esi
        xor edx, edx
        div ecx
        mov rax, qword[flipMapPtr]
        movsxd rcx, ebx
        mov esi, dword[rax + 4*rcx]
        movsxd rdx, edx
        mov edi, dword[rax + 4*rdx]
        mov dword[rax + 4*rcx], edi
        mov rax, qword[flipMapPtr]
        mov dword[rax + 4*rdx], esi
        inc r15d
        mov edx, dword[mapSizeX]
        mov ecx, dword[mapSizeY]
        jmp xonix_LBB20_11
xonix_LBB20_13:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
xonix_LBB20_2:
        mov dword[_ZZ13CreateFlipMapvE12lastMapSizeX], eax
        mov dword[_ZZ13CreateFlipMapvE12lastMapSizeY], ecx
        mov rdi, qword[flipMapPtr]
        test rdi, rdi
        je xonix_LBB20_4
        call _ZdlPv
        and qword[flipMapPtr], 0
        mov eax, dword[mapSizeX]
        mov ecx, dword[mapSizeY]
xonix_LBB20_4:
        imul ecx, eax
        mov eax, ecx
        cdq
        idiv r14d
        cdqe
        shl rax, 2
        cmp ecx, -3
        push -1
        pop rdi
        cmovge rdi, rax
        call _ZL8allocatem
        mov qword[flipMapPtr], rax
        mov ecx, dword[mapSizeY]
        xor esi, esi
        mov edx, dword[mapSizeX]
        xor edi, edi
xonix_LBB20_5:
        movzx r8d, di
        cmp ecx, r8d
        jle xonix_LBB20_10
        movsxd rsi, esi
        xor r8d, r8d
xonix_LBB20_7:
        movzx r9d, r8w
        cmp edx, r9d
        jle xonix_LBB20_14
        mov word[rax + 4*rsi], r8w
        mov word[rax + 4*rsi + 2], di
        inc rsi
        add r8d, 2
        jmp xonix_LBB20_7
xonix_LBB20_14:
        add edi, 2
        jmp xonix_LBB20_5
_Znam:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
_Z15ProcessEndTrackv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15d, dword[sTrackList+16]
        add dword[scoreCount], r15d
        xor r12d, r12d
        test r15d, r15d
        mov r13d, 0
        cmovg r13d, r15d
        lea rbx, [mapDiffList]
        lea r14, [rbp - 80]
xonix_LBB22_1:
        cmp r13, r12
        je xonix_LBB22_3
        mov rax, qword[sTrackList+8]
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 80], rax
        mov byte[rbp - 72], 4
        mov rdi, rbx
        mov rsi, r14
        call _ZN8CMapDiff3AddERK8sMapDiff
        inc r12
        jmp xonix_LBB22_1
xonix_LBB22_3:
        sub dword[levelFillCount], r15d
        and dword[sTrackList+16], 0
        movsxd rax, dword[heroDX]
        movsxd rcx, dword[heroDY]
        add rcx, rax
        add rcx, qword[heroPtr]
        mov qword[heroPtr], rcx
        mov al, byte[currentHero]
        lea rsi, [rbp - 80]
        mov qword[rsi], rcx
        mov byte[rsi + 8], al
        lea rdi, [mapDiffList]
        call _ZN8CMapDiff3AddERK8sMapDiff
        and dword[heroDX], 0
        and dword[heroDY], 0
        and dword[lastMoveDirection], 0
        mov rax, qword[worldMap]
        lea rcx, [rbp - 56]
        mov qword[rcx], rax
        xor ecx, ecx
        lea r12, [fillList]
        lea r13, [rbp - 48]
xonix_LBB22_4:
        mov edx, dword[mapSizeY]
        cmp ecx, edx
        jge xonix_LBB22_37
        xor edx, edx
        mov qword[rbp - 88], rcx
xonix_LBB22_6:
        cmp edx, dword[mapSizeX]
        jge xonix_LBB22_36
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je xonix_LBB22_8
        inc rax
        mov qword[rbp - 56], rax
        jmp xonix_LBB22_35
xonix_LBB22_8:
        mov dword[rbp - 60], edx
        and dword[fillList+16], 0
        mov rdi, r12
        lea rsi, [rbp - 56]
        call _ZN7MCArrayIPhE3AddERKS0_
        mov rax, qword[rbp - 56]
        mov byte[rax], 11
        xor ebx, ebx
        xor r14d, r14d
xonix_LBB22_9:
        movsxd r15, dword[fillList+16]
        cmp rbx, r15
        jge xonix_LBB22_27
        mov rax, qword[fillList+8]
        mov rcx, qword[rax + 8*rbx]
        lea rdx, [rcx + 1]
        mov qword[rbp - 48], rdx
        movzx ecx, byte[rcx + 1]
        cmp ecx, 3
        je xonix_LBB22_13
        test ecx, ecx
        jne xonix_LBB22_14
        mov rdi, r12
        mov rsi, r13
        call _ZN7MCArrayIPhE3AddERKS0_
        mov rax, qword[rbp - 48]
        mov byte[rax], 11
        mov rax, qword[fillList+8]
        jmp xonix_LBB22_14
xonix_LBB22_13:
        mov r14b, 1
xonix_LBB22_14:
        mov rcx, qword[rax + 8*rbx]
        lea rdx, [rcx - 1]
        mov qword[rbp - 48], rdx
        movzx ecx, byte[rcx - 1]
        cmp ecx, 3
        je xonix_LBB22_17
        test ecx, ecx
        jne xonix_LBB22_18
        mov rdi, r12
        mov rsi, r13
        call _ZN7MCArrayIPhE3AddERKS0_
        mov rax, qword[rbp - 48]
        mov byte[rax], 11
        mov rax, qword[fillList+8]
        jmp xonix_LBB22_18
xonix_LBB22_17:
        mov r14b, 1
xonix_LBB22_18:
        mov rdx, qword[rax + 8*rbx]
        movsxd rcx, dword[mapSizeX]
        sub rdx, rcx
        mov qword[rbp - 48], rdx
        movzx edx, byte[rdx]
        cmp edx, 3
        je xonix_LBB22_21
        test edx, edx
        jne xonix_LBB22_22
        mov rdi, r12
        mov rsi, r13
        call _ZN7MCArrayIPhE3AddERKS0_
        mov rax, qword[rbp - 48]
        mov byte[rax], 11
        mov rax, qword[fillList+8]
        movsxd rcx, dword[mapSizeX]
        jmp xonix_LBB22_22
xonix_LBB22_21:
        mov r14b, 1
xonix_LBB22_22:
        mov rax, qword[rax + 8*rbx]
        lea rdx, [rax + rcx]
        mov qword[rbp - 48], rdx
        movzx eax, byte[rax + rcx]
        cmp eax, 3
        je xonix_LBB22_25
        test eax, eax
        jne xonix_LBB22_26
        mov rdi, r12
        mov rsi, r13
        call _ZN7MCArrayIPhE3AddERKS0_
        mov rax, qword[rbp - 48]
        mov byte[rax], 11
        jmp xonix_LBB22_26
xonix_LBB22_25:
        mov r14b, 1
xonix_LBB22_26:
        inc rbx
        jmp xonix_LBB22_9
xonix_LBB22_27:
        test r14b, 1
        je xonix_LBB22_30
        and dword[fillList+16], 0
        jmp xonix_LBB22_29
xonix_LBB22_30:
        add dword[scoreCount], r15d
        test r15d, r15d
        mov ebx, 0
        cmovg ebx, r15d
        xor r14d, r14d
xonix_LBB22_31:
        cmp rbx, r14
        je xonix_LBB22_33
        mov rax, qword[fillList+8]
        mov rax, qword[rax + 8*r14]
        mov qword[rbp - 80], rax
        mov byte[rbp - 72], 4
        lea rdi, [mapDiffList]
        lea rsi, [rbp - 80]
        call _ZN8CMapDiff3AddERK8sMapDiff
        inc r14
        jmp xonix_LBB22_31
xonix_LBB22_33:
        sub dword[levelFillCount], r15d
xonix_LBB22_29:
        mov rcx, qword[rbp - 88]
        mov edx, dword[rbp - 60]
xonix_LBB22_35:
        inc edx
        jmp xonix_LBB22_6
xonix_LBB22_36:
        inc ecx
        jmp xonix_LBB22_4
xonix_LBB22_37:
        mov rax, qword[worldMap]
        mov qword[rbp - 56], rax
        xor ecx, ecx
xonix_LBB22_38:
        cmp ecx, edx
        jge xonix_LBB22_45
        xor edx, edx
        mov esi, dword[mapSizeX]
xonix_LBB22_40:
        cmp edx, esi
        jge xonix_LBB22_44
        cmp byte[rax], 11
        jne xonix_LBB22_43
        mov byte[rax], 0
        mov esi, dword[mapSizeX]
        mov rax, qword[rbp - 56]
xonix_LBB22_43:
        inc rax
        mov qword[rbp - 56], rax
        inc edx
        jmp xonix_LBB22_40
xonix_LBB22_44:
        inc ecx
        mov edx, dword[mapSizeY]
        jmp xonix_LBB22_38
xonix_LBB22_45:
        call _Z17checkAndSetBonus1v
        call _Z17checkAndSetBonus2v
        push 1
        pop rdi
        call _Z13ApplyMapDiffsb
        mov eax, dword[levelFillCount]
        cmp eax, dword[levelFillEdge]
        setle al
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2
_ZN7MCArrayIPhE3AddERKS0_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 16]
        movsxd rcx, dword[rdi + 20]
        cmp eax, ecx
        jge xonix_LBB23_2
        mov r15, qword[rbx + 8]
        jmp xonix_LBB23_6
xonix_LBB23_2:
        cmp ecx, -64
        lea rax, [8*rcx + 512]
        push -1
        pop rdi
        cmovge rdi, rax
        call _ZL8allocatem
        mov r15, rax
        movsxd r13, dword[rbx + 20]
        test r13, r13
        jle xonix_LBB23_5
        mov r12, qword[rbx + 8]
        mov rdx, r13
        shl rdx, 3
        mov rdi, r15
        mov rsi, r12
        call memcpy
        test r12, r12
        je xonix_LBB23_5
        mov rdi, r12
        call _ZdlPv
        mov r13d, dword[rbx + 20]
xonix_LBB23_5:
        add r13d, 64
        mov dword[rbx + 20], r13d
        mov qword[rbx + 8], r15
        mov eax, dword[rbx + 16]
xonix_LBB23_6:
        cdqe
        lea rdi, [r15 + 8*rax]
        push 8
        pop rdx
        mov rsi, r14
        call memcpy
        mov eax, dword[rbx + 16]
        inc eax
        mov dword[rbx + 16], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z13ApplyMapDiffsb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test edi, edi
        je xonix_LBB24_2
        call _Z14drawWndTitleGov
xonix_LBB24_2:
        mov r14d, dword[mapDiffList+16]
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
        shl r14, 4
        lea r12, [mapColours]
        push 8
        pop rbx
xonix_LBB24_3:
        cmp r14, r15
        je xonix_LBB24_5
        mov rax, qword[mapDiffList+8]
        movzx ecx, byte[rax + r15 + 8]
        mov rdi, qword[r12 + 8*rcx]
        mov rax, qword[rax + r15]
        sub rax, qword[worldMap]
        movsxd rcx, dword[mapSizeX]
        cqo
        idiv rcx
        lea ecx, [8*rdx]
        lea r8d, [8*rax]
        mov esi, ebx
        mov edx, ebx
        call _Z12kos_PutImagePK3RGBiiii
        add r15, 16
        jmp xonix_LBB24_3
xonix_LBB24_5:
        and dword[mapDiffList+16], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z8EatEnemyPh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        xor r12d, r12d
        lea r14, [mapEnemies]
xonix_LBB25_1:
        mov eax, dword[mapEnemies+16]
        mov rcx, qword[mapEnemies+8]
        test eax, eax
        cmovle eax, r12d
        xor r15d, r15d
xonix_LBB25_2:
        cmp rax, r15
        je xonix_LBB25_6
        mov rdi, qword[rcx + 8*r15]
        cmp qword[rdi + 8], rbx
        je xonix_LBB25_4
        inc r15
        jmp xonix_LBB25_2
xonix_LBB25_4:
        mov rax, qword[rdi]
        call qword[rax + 8]
        mov rdi, r14
        mov esi, r15d
        call _ZN7MCArrayIP13CGenericEnemyE8RemoveAtEi
        add dword[scoreCount], 100
        jmp xonix_LBB25_1
xonix_LBB25_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2
_ZN7MCArrayIP13CGenericEnemyE8RemoveAtEi:
        xor eax, eax
        test esi, esi
        js xonix_LBB26_6
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov ecx, dword[rdi + 16]
        mov edx, ecx
        sub edx, esi
        jle xonix_LBB26_5
        cmp edx, 1
        je xonix_LBB26_4
        mov rax, qword[rbx + 8]
        mov ecx, esi
        lea rdi, [rax + 8*rcx]
        lea rsi, [rax + 8*rcx]
        add rsi, 8
        movsxd rax, edx
        lea rdx, [8*rax - 8]
        call memmove
        mov ecx, dword[rbx + 16]
xonix_LBB26_4:
        dec ecx
        mov dword[rbx + 16], ecx
        push 1
        pop rax
xonix_LBB26_5:
        add rsp, 8
        pop rbx
        pop rbp
xonix_LBB26_6:
        ret
_Z8MoveHerov:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov ecx, dword[heroDX]
        mov edx, dword[heroDY]
        mov eax, ecx
        or eax, edx
        je xonix_LBB27_1
        mov rax, qword[heroPtr]
        add edx, ecx
        movsxd rdi, edx
        add rdi, rax
        mov rsi, qword[worldMap]
        sub rax, rsi
        movsxd r8, dword[mapSizeX]
        cqo
        idiv r8
        mov rcx, rdx
        mov rax, rdi
        sub rax, rsi
        cqo
        idiv r8
        mov qword[rbp - 32], rdi
        cmp rdi, rsi
        jb xonix_LBB27_5
        sub ecx, edx
        add ecx, -2
        cmp ecx, -3
        jb xonix_LBB27_5
        movsxd rax, dword[mapSizeY]
        imul rax, r8
        add rsi, rax
        cmp rdi, rsi
        jae xonix_LBB27_5
        movzx eax, byte[rdi]
        cmp dword[sTrackList+16], 0
        jle xonix_LBB27_21
        cmp eax, 8
        je xonix_LBB27_15
        mov bl, 1
        cmp eax, 2
        je xonix_LBB27_17
        cmp eax, 3
        je xonix_LBB27_19
        cmp eax, 4
        je xonix_LBB27_16
        cmp eax, 7
        je xonix_LBB27_14
        test eax, eax
        jne xonix_LBB27_38
        jmp xonix_LBB27_13
xonix_LBB27_5:
        and dword[heroDX], 0
        and dword[heroDY], 0
xonix_LBB27_1:
        xor ebx, ebx
xonix_LBB27_38:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
xonix_LBB27_21:
        cmp eax, 8
        je xonix_LBB27_29
        cmp eax, 2
        je xonix_LBB27_30
        cmp eax, 3
        je xonix_LBB27_32
        cmp eax, 4
        je xonix_LBB27_25
        cmp eax, 7
        je xonix_LBB27_28
        test eax, eax
        je xonix_LBB27_13
        jmp xonix_LBB27_33
xonix_LBB27_19:
        cmp dword[bonus1Count], 0
        jle xonix_LBB27_38
        jmp xonix_LBB27_20
xonix_LBB27_14:
        mov dword[bonus1Count], 250
        mov dword[currentHero], 9
        mov dword[currentTrack], 10
        jmp xonix_LBB27_16
xonix_LBB27_17:
        cmp dword[bonus1Count], 0
        jle xonix_LBB27_38
        call _Z8EatEnemyPh
        jmp xonix_LBB27_16
xonix_LBB27_15:
        inc dword[lifeCount]
xonix_LBB27_16:
        call _Z15ProcessEndTrackv
        mov byte[goToNextLevel], al
        jmp xonix_LBB27_1
xonix_LBB27_32:
        cmp dword[bonus1Count], 0
        jle xonix_LBB27_33
xonix_LBB27_20:
        call _Z8EatEnemyPh
xonix_LBB27_13:
        lea rdi, [sTrackList]
        lea rsi, [rbp - 32]
        call _ZN7MCArrayIPhE3AddERKS0_
xonix_LBB27_25:
        xor ebx, ebx
xonix_LBB27_34:
        mov rax, qword[heroPtr]
        cmp dword[sTrackList+16], 2
        jl xonix_LBB27_35
        mov ecx, dword[currentTrack]
        jmp xonix_LBB27_37
xonix_LBB27_35:
        push 4
        pop rcx
xonix_LBB27_37:
        lea r14, [rbp - 48]
        mov qword[r14], rax
        mov byte[r14 + 8], cl
        lea r15, [mapDiffList]
        mov rdi, r15
        mov rsi, r14
        call _ZN8CMapDiff3AddERK8sMapDiff
        mov rax, qword[rbp - 32]
        mov qword[heroPtr], rax
        mov cl, byte[currentHero]
        mov qword[r14], rax
        mov byte[r14 + 8], cl
        lea rsi, [rbp - 48]
        mov rdi, r15
        call _ZN8CMapDiff3AddERK8sMapDiff
        jmp xonix_LBB27_38
xonix_LBB27_28:
        mov dword[bonus1Count], 250
        jmp xonix_LBB27_25
xonix_LBB27_30:
        cmp dword[bonus1Count], 0
        jle xonix_LBB27_33
        call _Z8EatEnemyPh
        jmp xonix_LBB27_25
xonix_LBB27_33:
        mov bl, 1
        jmp xonix_LBB27_34
xonix_LBB27_29:
        inc dword[lifeCount]
        jmp xonix_LBB27_25
_Z11MoveEnemiesv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, dword[mapEnemies+16]
        xor r14d, r14d
        test ebx, ebx
        cmovle ebx, r14d
        xor r15d, r15d
xonix_LBB28_1:
        cmp rbx, r14
        je xonix_LBB28_3
        mov rax, qword[mapEnemies+8]
        mov rdi, qword[rax + 8*r14]
        mov rax, qword[rdi]
        call qword[rax + 16]
        movzx eax, al
        add r15d, eax
        inc r14
        jmp xonix_LBB28_1
xonix_LBB28_3:
        test r15d, r15d
        setne al
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z14drawWndTitleGov:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 56
        mov eax, dword[currentLevel]
        mov dword[rbp - 56], eax
        call _Z19GetCompletePercentsv
        mov dword[rbp - 52], eax
        mov eax, dword[lifeCount]
        mov dword[rbp - 48], eax
        mov eax, dword[scoreCount]
        mov dword[rbp - 44], eax
        mov eax, dword[bonus1Count]
        test eax, eax
        jle xonix_LBB29_1
        imul eax, eax, 100
        mov ecx, 250
        xor edx, edx
        div ecx
        mov dword[rbp - 40], eax
        lea rax, [goWndTitleSuperHero]
        jmp xonix_LBB29_3
xonix_LBB29_1:
        lea rax, [goWndTitle]
xonix_LBB29_3:
        lea rsi, [rbp - 64]
        mov qword[rsi], rax
        lea rbx, [WindowTitle]
        mov rdi, rbx
        call _Z7sprintkPcPK6PRINTK
        xor eax, eax
        lea rcx, [_ZZ14drawWndTitleGovE10prev_title]
xonix_LBB29_4:
        cmp rax, 64
        je xonix_LBB29_7
        mov dl, byte[rax + rbx]
        cmp dl, byte[rax + rcx]
        jne xonix_LBB29_8
        inc rax
        test dl, dl
        jne xonix_LBB29_4
xonix_LBB29_7:
        add rsp, 56
        pop rbx
        pop rbp
        ret
xonix_LBB29_8:
        lea rbx, [WindowTitle]
        mov rdi, rbx
        call _Z20kos_SetWindowCaptionPKc
        lea rdi, [_ZZ14drawWndTitleGovE10prev_title]
        mov rsi, rbx
        add rsp, 56
        pop rbx
        pop rbp
        jmp strcpy
_Z12kos_PutImagePK3RGBiiii:
        mov eax, r8d
        or eax, ecx
        js xonix_LBB30_6
        lea eax, [rcx + rsi]
        cmp eax, dword[_ZL1w]
        jg xonix_LBB30_6
        lea eax, [r8 + rdx]
        cmp eax, dword[_ZL1h]
        jg xonix_LBB30_6
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        test edx, edx
        cmovle edx, eax
        mov r9, 4301258752
xonix_LBB30_4:
        mov r10d, ecx
        mov r11d, esi
        cmp eax, edx
        jne xonix_LBB30_8
        jmp xonix_LBB30_5
xonix_LBB30_7:
        movzx ebx, word[rdi]
        movzx r14d, byte[rdi + 2]
        add rdi, 3
        shl r14d, 16
        or r14d, ebx
        mov ebx, dword[_ZL1w]
        imul ebx, r8d
        add ebx, r10d
        movsxd rbx, ebx
        mov dword[r9 + 4*rbx], r14d
        inc r10d
xonix_LBB30_8:
        sub r11d, 1
        jae xonix_LBB30_7
        inc eax
        inc r8d
        jmp xonix_LBB30_4
xonix_LBB30_5:
        mov byte[_ZL5dirty], 1
        pop rbx
        pop r14
        pop rbp
xonix_LBB30_6:
        ret
_Z15DeadHeroProcessv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        call _Z11native_notev
        mov r15d, dword[sTrackList+16]
        xor r12d, r12d
        test r15d, r15d
        cmovle r15d, r12d
        lea rbx, [mapDiffList]
        lea r14, [rbp - 48]
xonix_LBB31_1:
        cmp r15, r12
        je xonix_LBB31_3
        mov rax, qword[sTrackList+8]
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 48], rax
        mov byte[rbp - 40], 0
        mov rdi, rbx
        mov rsi, r14
        call _ZN8CMapDiff3AddERK8sMapDiff
        inc r12
        jmp xonix_LBB31_1
xonix_LBB31_3:
        mov rax, qword[heroPtr]
        cmp dword[sTrackList+16], 0
        setle cl
        shl cl, 2
        lea rsi, [rbp - 48]
        mov qword[rsi], rax
        mov byte[rsi + 8], cl
        lea rdi, [mapDiffList]
        call _ZN8CMapDiff3AddERK8sMapDiff
        and dword[sTrackList+16], 0
        mov rax, qword[worldMap]
xonix_LBB31_4:
        mov qword[heroPtr], rax
        cmp byte[rax], 4
        lea rax, [rax + 1]
        jne xonix_LBB31_4
        dec rax
        lea rsi, [rbp - 48]
        mov qword[rsi], rax
        mov bl, 1
        mov byte[rsi + 8], bl
        lea rdi, [mapDiffList]
        call _ZN8CMapDiff3AddERK8sMapDiff
        dec dword[lifeCount]
        and dword[heroDX], 0
        and dword[heroDY], 0
        mov byte[noBonus], bl
        and dword[lastMoveDirection], 0
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z11native_notev:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 42
        pop rsi
        push 51
        pop rdx
        push 10
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp native_call
_Z17CheckForNextLevelv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov bl, byte[goToNextLevel]
        cmp bl, 1
        jne xonix_LBB33_2
        call _Z13CreateFlipMapv
        mov byte[goToNextLevel], 0
        inc dword[currentLevel]
        mov dword[appState], 2
        and dword[flipMapCount], 0
xonix_LBB33_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z11SetGameVarsv:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        mov dword[currentLevel], eax
        mov dword[lifeCount], 3
        mov byte[noBonus], 1
        xor ecx, ecx
        mov byte[bonus1Set], cl
        and dword[bonus1Count], 0
        mov byte[bonus2Set], cl
        and dword[scoreCount], 0
        mov byte[goToNextLevel], cl
        or dword[enterName], -1
        mov dword[currentHero], eax
        mov dword[currentTrack], 5
        mov eax, dword[mapSizeX]
        lea ecx, [8*rax + 10]
        mov dword[wndSizeX], ecx
        mov ecx, dword[mapSizeY]
        lea edx, [8*rcx + 29]
        mov dword[wndSizeY], edx
        lea edx, [8*rax + 9]
        lea ecx, [8*rcx + 28]
        pop rbp
        jmp _Z16kos_ChangeWindowiiii
_Z17kos_GetSkinHeightv:
        push rbp
        mov rbp, rsp
        push 24
        pop rax
        pop rbp
        ret
_Z16kos_ChangeWindowiiii:
        push rbp
        mov rbp, rsp
        mov edi, edx
        push 100
        pop rdx
        mov esi, ecx
        mov ecx, edx
        call _ZL6resizeiiii
        mov byte[_ZL6redraw], 1
        pop rbp
        ret
_Z12SetEntryVarsv:
        push rbp
        mov rbp, rsp
        mov dword[wndSizeX], 408
        mov dword[wndSizeY], 151
        lea rdi, [MainWindowTitle]
        call _Z20kos_SetWindowCaptionPKc
        mov edx, dword[wndSizeX]
        dec edx
        mov ecx, dword[wndSizeY]
        dec ecx
        call _Z16kos_ChangeWindowiiii
        mov dword[_ZL4mode], 1
        pop rbp
        ret
_Z20kos_SetWindowCaptionPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        cmp rax, 63
        push 63
        pop rcx
        cmovb rcx, rax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
_Z23kos_SetKeyboardDataModei:
        push rbp
        mov rbp, rsp
        mov dword[_ZL4mode], edi
        pop rbp
        ret
_Z12ReleaseTop10v:
        push rbp
        mov rbp, rsp
        mov rdi, qword[top10Heroes]
        test rdi, rdi
        je xonix_LBB40_2
        add rdi, 8
        lea rsi, [heroTbl]
        mov edx, 160
        call memcpy
        mov rdi, qword[top10Heroes]
        call _ZN11hiScoreFile10SaveToDiskEv
        mov rdi, qword[top10Heroes]
        test rdi, rdi
        je xonix_LBB40_2
        mov rax, qword[rdi]
        pop rbp
        jmp qword[rax + 8]
xonix_LBB40_2:
        pop rbp
        ret
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
xonix_LBB41_1:
        cmp rdx, rcx
        je xonix_LBB41_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp xonix_LBB41_1
xonix_LBB41_2:
        pop rbp
        ret
        align 2
_ZN11hiScoreFile10SaveToDiskEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r13, rdi
        mov edi, 6400
        call _ZL8allocatem
        mov r14, rax
        xor ebx, ebx
        call _Z7rtlRandv
        mov dword[rbp - 48], eax
        mov r15d, 505
        push 31
        pop r12
xonix_LBB42_1:
        cmp rbx, 800
        je xonix_LBB42_2
        call _Z7rtlRandv
        xor edx, edx
        div r15d
        mov dword[r14 + 8*rbx], edx
        call _Z7rtlRandv
        xor edx, edx
        div r12d
        inc edx
        mov dword[r14 + 8*rbx + 4], edx
        inc rbx
        jmp xonix_LBB42_1
xonix_LBB42_2:
        mov qword[rbp - 64], r13
        lea rax, [r13 + 8]
        mov qword[rbp - 72], rax
        mov eax, 799
        mov r13d, 1598
xonix_LBB42_3:
        test eax, eax
        js xonix_LBB42_5
        mov dword[rbp - 52], eax
        mov eax, r13d
        mov r15d, dword[r14 + 4*rax]
        add r15, qword[rbp - 72]
        mov bl, byte[r14 + 4*rax + 4]
        mov r12, r14
        lea r14, [rbp - 44]
        mov rdi, r14
        mov rsi, r15
        push 4
        pop rdx
        call memcpy
        mov eax, dword[rbp - 44]
        mov ecx, ebx
        rol eax, cl
        bswap eax
        mov dword[rbp - 44], eax
        mov rdi, r15
        mov rsi, r14
        mov r14, r12
        push 4
        pop rdx
        call memcpy
        mov eax, dword[rbp - 52]
        dec eax
        add r13d, -2
        jmp xonix_LBB42_3
xonix_LBB42_5:
        mov rdi, r14
        call _ZdlPv
        mov rax, qword[rbp - 64]
        mov ecx, dword[rbp - 48]
        mov dword[rax + 516], ecx
        lea rdi, [rax + 520]
        mov dword[rax + 520], 2
        mov dword[rax + 532], 512
        call _Z20kos_FileSystemAccessP11kosFileInfo
        test rax, rax
        sete al
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z12PrepareTop10v:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, 800
        call _ZL8allocatem
        mov rbx, rax
        mov rdi, rax
        call _ZN11hiScoreFileC2Ev
        mov qword[top10Heroes], rbx
        movsxd rax, dword[_ZL10hook_count]
        cmp rax, 16
        je xonix_LBB43_2
        lea ecx, [rax + 1]
        mov dword[_ZL10hook_count], ecx
        lea rcx, [_ZL10exit_hooks]
        lea rdx, [_Z12ReleaseTop10v]
        mov qword[rcx + 8*rax], rdx
xonix_LBB43_2:
        mov rdi, rbx
        call _ZN11hiScoreFile12LoadFromDiskEv
        test al, al
        je xonix_LBB43_3
        mov rsi, qword[top10Heroes]
        add rsi, 8
        lea rdi, [heroTbl]
        mov edx, 160
        add rsp, 8
        pop rbx
        pop rbp
        jmp memcpy
xonix_LBB43_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Znwm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
        align 2
_ZN11hiScoreFileC2Ev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rax, [_ZTV11hiScoreFile+16]
        mov qword[rdi], rax
        lea rbx, [rdi + 8]
        mov qword[rdi + 536], rbx
        xorps xmm0, xmm0
        movups dqword[rdi + 520], xmm0
        add rdi, 544
        lea rsi, [top10FilePath]
        mov edx, 256
        call memcpy
        xor r14d, r14d
xonix_LBB45_1:
        cmp r14, 128
        je xonix_LBB45_3
        call _Z7rtlRandv
        mov dword[rbx + 4*r14], eax
        inc r14
        jmp xonix_LBB45_1
xonix_LBB45_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2
_ZN11hiScoreFile12LoadFromDiskEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        add rdi, 520
        and dword[rbx + 520], 0
        mov dword[rbx + 532], 512
        call _Z20kos_FileSystemAccessP11kosFileInfo
        test rax, rax
        jne xonix_LBB46_5
        mov qword[rbp - 56], rax
        mov eax, dword[rbx + 516]
        add rbx, 8
        mov qword[rbp - 64], rbx
        cmp eax, 1
        adc eax, 0
        mov dword[_ZL4seed], eax
        mov r15d, 800
        push 4
        pop r14
xonix_LBB46_2:
        sub r15d, 1
        jb xonix_LBB46_4
        call _Z7rtlRandv
        xor edx, edx
        mov ecx, 505
        div ecx
        mov r13d, edx
        call _Z7rtlRandv
        xor edx, edx
        push 31
        pop rcx
        div ecx
        lea ebx, [rdx + 1]
        add r13, qword[rbp - 64]
        lea r12, [rbp - 44]
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call memcpy
        mov eax, dword[rbp - 44]
        bswap eax
        mov ecx, ebx
        ror eax, cl
        mov dword[rbp - 44], eax
        mov rdi, r13
        mov rsi, r12
        mov rdx, r14
        call memcpy
        jmp xonix_LBB46_2
xonix_LBB46_4:
        call clock_ticks
        cmp eax, 2
        push 1
        pop rcx
        cmovae ecx, eax
        mov dword[_ZL4seed], ecx
        mov rax, qword[rbp - 56]
xonix_LBB46_5:
        test rax, rax
        sete al
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z10SetUpTop10v:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        lea rbx, [rbp - 17]
xonix_LBB47_1:
        call _Z17kos_CheckForEventv
        cmp eax, 2
        jne xonix_LBB47_3
        mov rdi, rbx
        call _Z10kos_GetKeyRh
        jmp xonix_LBB47_1
xonix_LBB47_3:
        and dword[_ZL4mode], 0
        lea rdi, [Top10WndTitle]
        call _Z20kos_SetWindowCaptionPKc
        mov edx, 183
        mov ecx, 150
        call _Z16kos_ChangeWindowiiii
        lea rbx, [heroTbl]
        xor r14d, r14d
        mov eax, dword[scoreCount]
xonix_LBB47_4:
        cmp r14, 10
        je xonix_LBB47_11
        cmp dword[rbx + 12], eax
        jb xonix_LBB47_6
        inc r14
        add rbx, 16
        jmp xonix_LBB47_4
xonix_LBB47_6:
        push 9
        pop rax
        lea rcx, [heroTbl+144]
xonix_LBB47_7:
        cmp rax, r14
        jbe xonix_LBB47_10
        dec rax
        movaps xmm0, dqword[rcx - 16]
        movaps dqword[rcx], xmm0
        add rcx, -16
        jmp xonix_LBB47_7
xonix_LBB47_10:
        mov rdi, rbx
        call _ZN11hiScoreHero9ClearNameEv
        mov eax, dword[scoreCount]
        mov dword[rbx + 12], eax
        mov dword[enterName], r14d
        and dword[enterCharNdx], 0
xonix_LBB47_11:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
_Z17kos_CheckForEventv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        pop rbp
        jmp _Z16kos_WaitForEventj
_Z10kos_GetKeyRh:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL10cached_key]
        and dword[_ZL10cached_key], 0
        test eax, eax
        je xonix_LBB49_1
        mov edx, dword[_ZL4mode]
        mov ecx, eax
        sar ecx, 8
        cmp edx, 1
        mov esi, eax
        cmove esi, ecx
        mov byte[rdi], sil
        test edx, edx
        jne xonix_LBB49_18
        cmp ecx, 1
        je xonix_LBB49_4
        cmp ecx, 336
        je xonix_LBB49_13
        cmp ecx, 28
        je xonix_LBB49_12
        cmp ecx, 328
        je xonix_LBB49_14
        cmp ecx, 331
        je xonix_LBB49_16
        cmp ecx, 333
        je xonix_LBB49_15
        cmp ecx, 14
        jne xonix_LBB49_18
        mov cl, 8
        jmp xonix_LBB49_17
xonix_LBB49_1:
        xor ecx, ecx
xonix_LBB49_17:
        mov byte[rdi], cl
xonix_LBB49_18:
        test eax, eax
        setne al
        pop rbp
        ret
xonix_LBB49_14:
        mov cl, -78
        jmp xonix_LBB49_17
xonix_LBB49_15:
        mov cl, -77
        jmp xonix_LBB49_17
xonix_LBB49_16:
        mov cl, -80
        jmp xonix_LBB49_17
xonix_LBB49_4:
        mov cl, 27
        jmp xonix_LBB49_17
xonix_LBB49_12:
        mov cl, 13
        jmp xonix_LBB49_17
xonix_LBB49_13:
        mov cl, -79
        jmp xonix_LBB49_17
        align 2
_ZN11hiScoreHero9ClearNameEv:
        push rbp
        mov rbp, rsp
        xor eax, eax
xonix_LBB50_1:
        cmp rax, 12
        je xonix_LBB50_3
        mov byte[rdi + rax], 46
        inc rax
        jmp xonix_LBB50_1
xonix_LBB50_3:
        pop rbp
        ret
_Z8kos_Mainv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[wndSizeX], 408
        mov dword[wndSizeY], 151
        lea rbx, [_ZL10kosExePath]
        push 47
        pop rsi
        mov rdi, rbx
        call strrchr
        test rax, rax
        je xonix_LBB51_110
        mov r14, rax
        mov byte[rax + 1], 0
        lea r15, [top10FilePath]
        mov rdi, r15
        mov rsi, rbx
        call strcpy
        sub r14, rbx
        lea rdi, [r14 + r15]
        inc rdi
        lea rsi, [xonix_L_str_5]
        call strcpy
        mov dword[_ZL4mode], 1
        call _Z12PrepareTop10v
        push -1
        pop rbx
        lea r14, [rbp - 41]
        push 1
        pop r15
xonix_LBB51_2:
        mov eax, dword[appState]
        cmp eax, 6
        je xonix_LBB51_31
        cmp eax, 1
        je xonix_LBB51_41
        cmp eax, 2
        je xonix_LBB51_38
        cmp eax, 3
        je xonix_LBB51_14
        cmp eax, 4
        je xonix_LBB51_25
        cmp eax, 5
        je xonix_LBB51_18
        test eax, eax
        jne xonix_LBB51_2
        mov edi, ebx
        call _Z16kos_WaitForEventj
        test eax, eax
        je xonix_LBB51_2
        cmp eax, 3
        je xonix_LBB51_63
        cmp eax, 2
        jne xonix_LBB51_62
        mov rdi, r14
        call _Z10kos_GetKeyRh
        movzx eax, byte[rbp - 41]
        cmp eax, 2
        je xonix_LBB51_71
        cmp eax, 3
        jne xonix_LBB51_2
        jmp xonix_LBB51_109
xonix_LBB51_14:
        mov edi, r15d
        call _Z16kos_WaitForEventj
        cmp eax, 1
        jne xonix_LBB51_16
        call _Z13DrawAppWindowv
xonix_LBB51_16:
        mov eax, dword[flipMapCount]
        lea ecx, [rax + 1]
        mov dword[flipMapCount], ecx
        cmp eax, 99
        jl xonix_LBB51_2
        call _Z13clearWorldMapv
        and dword[flipMapCount], 0
        call _Z12initWorldMapv
        mov dword[appState], 1
        jmp xonix_LBB51_62
xonix_LBB51_18:
        mov edi, ebx
        call _Z16kos_WaitForEventj
        test eax, eax
        je xonix_LBB51_2
        cmp eax, 1
        je xonix_LBB51_62
        cmp eax, 3
        jne xonix_LBB51_22
        cmp dword[_ZL9button_id], 1
        jne xonix_LBB51_2
        jmp xonix_LBB51_24
xonix_LBB51_22:
        mov rdi, r14
        call _Z10kos_GetKeyRh
        cmp byte[rbp - 41], 0
        js xonix_LBB51_22
        je xonix_LBB51_2
xonix_LBB51_24:
        mov dword[appState], 6
        call _Z10SetUpTop10v
        jmp xonix_LBB51_62
xonix_LBB51_25:
        mov edi, ebx
        call _Z16kos_WaitForEventj
        test eax, eax
        je xonix_LBB51_2
        cmp eax, 1
        je xonix_LBB51_62
        cmp eax, 3
        je xonix_LBB51_57
xonix_LBB51_28:
        mov rdi, r14
        call _Z10kos_GetKeyRh
        cmp byte[rbp - 41], 0
        js xonix_LBB51_28
        je xonix_LBB51_2
        mov dword[appState], 1
        jmp xonix_LBB51_2
xonix_LBB51_31:
        mov edi, ebx
        call _Z16kos_WaitForEventj
        test eax, eax
        je xonix_LBB51_2
        cmp eax, 3
        je xonix_LBB51_57
        cmp eax, 2
        jne xonix_LBB51_62
        mov rdi, r14
        call _Z10kos_GetKeyRh
        movsxd rax, dword[enterName]
        mov cl, byte[rbp - 41]
        test rax, rax
        js xonix_LBB51_72
        movzx edx, cl
        cmp edx, 8
        je xonix_LBB51_74
        cmp edx, 13
        jne xonix_LBB51_76
xonix_LBB51_37:
        or dword[enterName], -1
        mov rdi, qword[top10Heroes]
        add rdi, 8
        mov edx, 160
        lea rsi, [heroTbl]
        call memcpy
        mov rdi, qword[top10Heroes]
        call _ZN11hiScoreFile10SaveToDiskEv
        jmp xonix_LBB51_62
xonix_LBB51_38:
        mov edi, r15d
        call _Z16kos_WaitForEventj
        cmp eax, 1
        je xonix_LBB51_58
        cmp eax, 2
        jne xonix_LBB51_59
xonix_LBB51_40:
        mov rdi, r14
        call _Z10kos_GetKeyRh
        test al, al
        jne xonix_LBB51_40
        jmp xonix_LBB51_60
xonix_LBB51_41:
        mov edi, dword[loopDelay]
        call _Z9kos_Pausej
        mov eax, dword[bonus1Count]
        test eax, eax
        jle xonix_LBB51_43
        lea ecx, [rax - 1]
        mov dword[bonus1Count], ecx
        push 10
        pop rcx
        push 9
        pop rdx
        cmp eax, 1
        jne xonix_LBB51_44
xonix_LBB51_43:
        push 5
        pop rcx
        mov edx, r15d
xonix_LBB51_44:
        mov dword[currentHero], edx
        mov dword[currentTrack], ecx
        mov edi, r15d
        call _Z16kos_WaitForEventj
        test eax, eax
        je xonix_LBB51_99
        cmp eax, 1
        je xonix_LBB51_70
        cmp eax, 3
        jne xonix_LBB51_49
        mov r13b, 1
        cmp dword[_ZL9button_id], 1
        jne xonix_LBB51_106
        call _Z9xonixFreev
        xor r13d, r13d
        jmp xonix_LBB51_106
xonix_LBB51_49:
        mov rdi, r14
        call _Z10kos_GetKeyRh
        movzx eax, byte[rbp - 41]
        test al, al
        js xonix_LBB51_49
        cmp eax, 80
        je xonix_LBB51_85
        cmp eax, 57
        je xonix_LBB51_84
        cmp eax, 72
        je xonix_LBB51_78
        cmp eax, 75
        je xonix_LBB51_82
        cmp eax, 77
        je xonix_LBB51_80
        cmp eax, 1
        jne xonix_LBB51_99
        call _Z12SetEntryVarsv
        and dword[appState], 0
        call _Z13clearWorldMapv
        jmp xonix_LBB51_62
xonix_LBB51_57:
        cmp dword[_ZL9button_id], 1
        jne xonix_LBB51_2
        jmp xonix_LBB51_109
xonix_LBB51_58:
        call _Z13DrawAppWindowv
        jmp xonix_LBB51_60
xonix_LBB51_59:
        mov r13, qword[worldMap]
        mov rax, qword[flipMapPtr]
        movsxd rcx, dword[flipMapCount]
        movzx edx, word[rax + 4*rcx]
        movzx eax, word[rax + 4*rcx + 2]
        movsxd r15, dword[mapSizeX]
        imul r15, rax
        add r15, rdx
        lea rbx, [r15 + r13]
        mov qword[rbp - 64], rbx
        mov al, 6
        mov byte[rbp - 56], al
        lea r12, [mapDiffList]
        mov rdi, r12
        lea rsi, [rbp - 64]
        call _ZN8CMapDiff3AddERK8sMapDiff
        lea rax, [r15 + r13]
        inc rax
        mov qword[rbp - 64], rax
        mov r15b, 6
        mov byte[rbp - 56], r15b
        mov rdi, r12
        lea r13, [rbp - 64]
        mov rsi, r13
        call _ZN8CMapDiff3AddERK8sMapDiff
        movsxd rax, dword[mapSizeX]
        add rax, rbx
        mov qword[rbp - 64], rax
        mov byte[rbp - 56], r15b
        mov rdi, r12
        mov rsi, r13
        call _ZN8CMapDiff3AddERK8sMapDiff
        movsxd rax, dword[mapSizeX]
        add rax, rbx
        inc rax
        push -1
        pop rbx
        mov qword[rbp - 64], rax
        mov byte[rbp - 56], r15b
        push 1
        pop r15
        mov rdi, r12
        mov rsi, r13
        call _ZN8CMapDiff3AddERK8sMapDiff
        xor edi, edi
        call _Z13ApplyMapDiffsb
xonix_LBB51_60:
        mov ecx, dword[flipMapCount]
        inc ecx
        mov dword[flipMapCount], ecx
        mov eax, dword[mapSizeY]
        imul eax, dword[mapSizeX]
        cdq
        push 4
        pop rsi
        idiv esi
        cmp ecx, eax
        jl xonix_LBB51_2
        and dword[flipMapCount], 0
        mov dword[appState], 3
xonix_LBB51_62:
        call _Z13DrawAppWindowv
        jmp xonix_LBB51_2
xonix_LBB51_63:
        mov eax, dword[_ZL9button_id]
        cmp eax, 2
        je xonix_LBB51_96
        cmp eax, 3
        je xonix_LBB51_94
        cmp eax, 4
        je xonix_LBB51_88
        cmp eax, 5
        je xonix_LBB51_91
        cmp eax, 6
        je xonix_LBB51_89
        cmp eax, 7
        je xonix_LBB51_93
        cmp eax, 1
        jne xonix_LBB51_62
        jmp xonix_LBB51_111
xonix_LBB51_70:
        call _Z13DrawAppWindowv
        jmp xonix_LBB51_105
xonix_LBB51_71:
        mov dword[appState], 1
        call _Z11SetGameVarsv
        call _Z12initWorldMapv
        jmp xonix_LBB51_2
xonix_LBB51_72:
        cmp cl, 27
        jne xonix_LBB51_2
        call _Z12SetEntryVarsv
        call _Z13clearWorldMapv
        and dword[appState], 0
        jmp xonix_LBB51_62
xonix_LBB51_74:
        mov ecx, dword[enterCharNdx]
        test ecx, ecx
        jle xonix_LBB51_62
        shl rax, 4
        lea rdx, [heroTbl]
        add rax, rdx
        dec ecx
        mov dword[enterCharNdx], ecx
        mov byte[rcx + rax], 46
        jmp xonix_LBB51_62
xonix_LBB51_76:
        cmp cl, 32
        jb xonix_LBB51_62
        shl rax, 4
        lea rdx, [heroTbl]
        add rax, rdx
        movsxd rdx, dword[enterCharNdx]
        lea esi, [rdx + 1]
        mov dword[enterCharNdx], esi
        mov byte[rdx + rax], cl
        cmp esi, 12
        jae xonix_LBB51_37
        jmp xonix_LBB51_62
xonix_LBB51_78:
        and dword[heroDX], 0
        cmp dword[lastMoveDirection], 80
        je xonix_LBB51_86
        xor eax, eax
        sub eax, dword[mapSizeX]
        mov dword[heroDY], eax
        mov dword[lastMoveDirection], 72
        jmp xonix_LBB51_99
xonix_LBB51_80:
        and dword[heroDY], 0
        cmp dword[lastMoveDirection], 75
        je xonix_LBB51_83
        mov dword[heroDX], 1
        mov dword[lastMoveDirection], 77
        jmp xonix_LBB51_99
xonix_LBB51_82:
        and dword[heroDY], 0
        cmp dword[lastMoveDirection], 77
        jne xonix_LBB51_97
xonix_LBB51_83:
        and dword[heroDX], 0
        jmp xonix_LBB51_87
xonix_LBB51_84:
        mov dword[appState], 4
        jmp xonix_LBB51_99
xonix_LBB51_85:
        and dword[heroDX], 0
        cmp dword[lastMoveDirection], 72
        jne xonix_LBB51_98
xonix_LBB51_86:
        and dword[heroDY], 0
xonix_LBB51_87:
        and dword[lastMoveDirection], 0
xonix_LBB51_99:
        call _Z8MoveHerov
        test al, al
        je xonix_LBB51_101
        call _Z15DeadHeroProcessv
        jmp xonix_LBB51_102
xonix_LBB51_101:
        mov r13b, 1
        call _Z17CheckForNextLevelv
        test al, al
        jne xonix_LBB51_106
xonix_LBB51_102:
        call _Z11MoveEnemiesv
        test al, al
        je xonix_LBB51_104
        call _Z15DeadHeroProcessv
xonix_LBB51_104:
        push 1
        pop rdi
        call _Z13ApplyMapDiffsb
xonix_LBB51_105:
        mov r13b, 1
xonix_LBB51_106:
        cmp dword[lifeCount], 0
        jg xonix_LBB51_108
        mov dword[appState], 5
        call _Z13DrawAppWindowv
xonix_LBB51_108:
        test r13b, r13b
        push 1
        pop r15
        jne xonix_LBB51_2
        jmp xonix_LBB51_110
xonix_LBB51_88:
        mov eax, dword[loopDelay]
        cmp eax, 3
        push 2
        pop rcx
        cmovl eax, ecx
        dec eax
        jmp xonix_LBB51_92
xonix_LBB51_89:
        mov eax, dword[mapSizeY]
        cmp eax, 54
        push 54
        pop rcx
        cmovge eax, ecx
        add eax, 2
        jmp xonix_LBB51_90
xonix_LBB51_91:
        mov eax, dword[loopDelay]
        cmp eax, 19
        push 19
        pop rcx
        cmovge eax, ecx
        inc eax
xonix_LBB51_92:
        mov dword[loopDelay], eax
        jmp xonix_LBB51_62
xonix_LBB51_93:
        mov eax, dword[mapSizeY]
        cmp eax, 31
        push 30
        pop rcx
        cmovl eax, ecx
        add eax, -2
xonix_LBB51_90:
        mov dword[mapSizeY], eax
        jmp xonix_LBB51_62
xonix_LBB51_94:
        mov eax, dword[mapSizeX]
        cmp eax, 51
        push 50
        pop rcx
        cmovl eax, ecx
        add eax, -2
        jmp xonix_LBB51_95
xonix_LBB51_96:
        mov eax, dword[mapSizeX]
        cmp eax, 94
        push 94
        pop rcx
        cmovge eax, ecx
        add eax, 2
xonix_LBB51_95:
        mov dword[mapSizeX], eax
        jmp xonix_LBB51_62
xonix_LBB51_97:
        or dword[heroDX], -1
        mov dword[lastMoveDirection], 75
        jmp xonix_LBB51_99
xonix_LBB51_98:
        mov eax, dword[mapSizeX]
        mov dword[heroDY], eax
        mov dword[lastMoveDirection], 80
        jmp xonix_LBB51_99
xonix_LBB51_109:
        call _Z9xonixFreev
xonix_LBB51_110:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xonix_LBB51_111:
        call _Z9xonixFreev
        call _Z13DrawAppWindowv
        jmp xonix_LBB51_110
strrchr:
        push rbp
        mov rbp, rsp
        xor eax, eax
xonix_LBB52_1:
        movsx ecx, byte[rdi]
        cmp esi, ecx
        cmove rax, rdi
        inc rdi
        test ecx, ecx
        jne xonix_LBB52_1
        pop rbp
        ret
_Z17rtlDebugOutStringPKc:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
strcpy:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        lea rdx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
_Z16kos_WaitForEventj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        call _ZL5flushv
        cmp byte[_ZL6redraw], 1
        jne xonix_LBB55_2
        mov byte[_ZL6redraw], 0
        push 1
        jmp xonix_LBB55_20
xonix_LBB55_2:
        call clock_ticks
        mov ecx, ebx
        add rcx, rax
        mov qword[rbp - 48], rcx
        push -1
        pop r14
        lea r15, [_ZL7buttons]
xonix_LBB55_3:
        mov rcx, r14
        cmp ebx, -1
        je xonix_LBB55_5
        call clock_ticks
        mov rcx, qword[rbp - 48]
        sub rcx, rax
xonix_LBB55_5:
        xor r12d, r12d
        test rcx, rcx
        mov edx, 0
        cmovg rdx, rcx
        cmp ebx, -1
        cmove rdx, rcx
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je xonix_LBB55_21
        mov r13, rax
        test r13b, 1
        je xonix_LBB55_8
        call key_event
        test ax, ax
        jns xonix_LBB55_19
xonix_LBB55_8:
        test r13b, 2
        jne xonix_LBB55_10
xonix_LBB55_9:
        mov rcx, r14
        cmp ebx, -1
        je xonix_LBB55_5
        jmp xonix_LBB55_17
xonix_LBB55_10:
        call click_event
        movzx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL2nb]
        test edx, edx
        mov esi, 0
        cmovle edx, esi
        imul rdx, rdx, 20
        xor esi, esi
xonix_LBB55_11:
        cmp rdx, rsi
        je xonix_LBB55_9
        mov r8d, dword[rsi + r15]
        cmp ecx, r8d
        jl xonix_LBB55_16
        mov edi, dword[rsi + r15 + 4]
        cmp eax, edi
        jl xonix_LBB55_16
        add r8d, dword[rsi + r15 + 8]
        cmp ecx, r8d
        jge xonix_LBB55_16
        add edi, dword[rsi + r15 + 12]
        cmp eax, edi
        jl xonix_LBB55_18
xonix_LBB55_16:
        add rsi, 20
        jmp xonix_LBB55_11
xonix_LBB55_17:
        call clock_ticks
        cmp rax, qword[rbp - 48]
        jl xonix_LBB55_3
        jmp xonix_LBB55_21
xonix_LBB55_18:
        mov eax, dword[rsi + r15 + 16]
        mov dword[_ZL9button_id], eax
        push 3
        jmp xonix_LBB55_20
xonix_LBB55_19:
        mov dword[_ZL10cached_key], eax
        push 2
xonix_LBB55_20:
        pop r12
xonix_LBB55_21:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z13DrawAppWindowv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and word[process_info], 0
        mov eax, dword[appState]
        lea ecx, [rax - 3]
        cmp ecx, 2
        jb xonix_LBB56_8
        test eax, eax
        je xonix_LBB56_7
        cmp eax, 1
        je xonix_LBB56_8
        cmp eax, 2
        je xonix_LBB56_10
        cmp eax, 5
        je xonix_LBB56_9
        cmp eax, 6
        jne xonix_LBB56_11
        call _Z15DrawTop10Windowv
        jmp xonix_LBB56_11
xonix_LBB56_8:
        call _Z12drawWorldMapv
        jmp xonix_LBB56_11
xonix_LBB56_9:
        call _Z12drawWorldMapv
        mov eax, dword[wndSizeX]
        add eax, -10
        push 2
        pop rbx
        cdq
        idiv ebx
        lea edi, [rax - 64]
        mov eax, dword[wndSizeY]
        add eax, -29
        cdq
        idiv ebx
        lea esi, [rax - 16]
        push 32
        pop rcx
        push 1
        pop r8
        mov edx, 128
        mov r9d, 1271699
        call _Z16kos_DefineButtoniiiiij
        mov eax, dword[wndSizeX]
        add eax, -10
        cdq
        idiv ebx
        lea edi, [rax - 60]
        mov eax, dword[wndSizeY]
        add eax, -29
        cdq
        idiv ebx
        lea esi, [rax - 4]
        lea r8, [thatsAllStr]
        push 16
        pop rdx
        push 14
        pop r9
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        jmp xonix_LBB56_11
xonix_LBB56_10:
        call _Z19drawWorldMapForFlipv
        jmp xonix_LBB56_11
xonix_LBB56_7:
        call _Z15DrawEntryScreenv
xonix_LBB56_11:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL5flushv
_Z12initWorldMapv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd rax, dword[mapSizeX]
        movsxd rbx, dword[mapSizeY]
        imul rbx, rax
        mov rdi, rbx
        call _ZL8allocatem
        mov qword[worldMap], rax
        xor ecx, ecx
xonix_LBB57_1:
        cmp rbx, rcx
        je xonix_LBB57_3
        mov byte[rax + rcx], 0
        inc rcx
        jmp xonix_LBB57_1
xonix_LBB57_3:
        imul eax, dword[currentLevel], 31
        add eax, 30
        mov dword[levelFillEdge], eax
        mov edx, dword[mapSizeX]
        lea eax, [rdx - 4]
        mov ecx, dword[mapSizeY]
        add ecx, -4
        imul ecx, eax
        mov dword[levelFillCount], ecx
        cmp byte[noBonus], 0
        jne xonix_LBB57_5
        inc dword[lifeCount]
xonix_LBB57_5:
        xor eax, eax
        mov byte[noBonus], al
        mov byte[bonus1Set], al
        mov byte[bonus2Set], al
        and dword[bonus1Count], 0
        mov byte[goToNextLevel], al
        mov dword[currentHero], 1
        mov dword[currentTrack], 5
        mov cl, 4
xonix_LBB57_6:
        movsxd rdx, edx
        cmp rax, rdx
        jge xonix_LBB57_7
        mov rdx, qword[worldMap]
        mov byte[rdx + rax], cl
        movsxd rdx, dword[mapSizeX]
        add rdx, qword[worldMap]
        mov byte[rax + rdx], cl
        movsxd rdx, dword[mapSizeY]
        add rdx, -2
        movsxd rsi, dword[mapSizeX]
        imul rsi, rdx
        add rsi, qword[worldMap]
        mov byte[rax + rsi], cl
        movsxd rdx, dword[mapSizeY]
        dec rdx
        movsxd rsi, dword[mapSizeX]
        imul rsi, rdx
        add rsi, qword[worldMap]
        mov byte[rax + rsi], cl
        inc rax
        mov edx, dword[mapSizeX]
        jmp xonix_LBB57_6
xonix_LBB57_7:
        push 3
        pop rcx
        mov dl, 4
xonix_LBB57_8:
        lea edi, [rcx - 1]
        mov r8d, dword[mapSizeY]
        add r8d, -2
        mov rsi, qword[worldMap]
        mov eax, dword[mapSizeX]
        cmp edi, r8d
        jge xonix_LBB57_10
        imul eax, edi
        cdqe
        mov byte[rsi + rax], dl
        mov rax, qword[worldMap]
        movsxd rsi, dword[mapSizeX]
        movsxd rdi, edi
        imul rdi, rsi
        mov byte[rax + rdi + 1], dl
        mov rax, qword[worldMap]
        mov esi, dword[mapSizeX]
        imul esi, ecx
        movsxd rsi, esi
        mov byte[rax + rsi - 2], dl
        mov rax, qword[worldMap]
        mov esi, dword[mapSizeX]
        imul esi, ecx
        movsxd rsi, esi
        mov byte[rax + rsi - 1], dl
        inc ecx
        jmp xonix_LBB57_8
xonix_LBB57_10:
        push 2
        pop rcx
        cdq
        idiv ecx
        cdqe
        lea rcx, [rsi + rax]
        mov qword[heroPtr], rcx
        mov byte[rsi + rax], 1
        and dword[heroDX], 0
        and dword[heroDY], 0
        xor r13d, r13d
        lea r14, [mapEnemies]
        lea r15, [rbp - 48]
xonix_LBB57_11:
        mov ebx, dword[currentLevel]
        cmp r13d, ebx
        jge xonix_LBB57_12
        call _Z7rtlRandv
        mov ecx, dword[mapSizeX]
        mov esi, dword[mapSizeY]
        add esi, -2
        imul esi, ecx
        xor edx, edx
        div esi
        lea edx, [rdx + 2*rcx]
xonix_LBB57_17:
        mov rax, qword[worldMap]
        movsxd rbx, edx
        cmp byte[rax + rbx], 4
        je xonix_LBB57_19
        call _Z7rtlRandv
        mov ecx, dword[mapSizeY]
        imul ecx, dword[mapSizeX]
        xor edx, edx
        div ecx
        jmp xonix_LBB57_17
xonix_LBB57_19:
        push 24
        pop rdi
        call _ZL8allocatem
        mov r12, rax
        and qword[rax + 16], 0
        lea rax, [_ZTV10CWallEnemy+16]
        mov qword[r12], rax
        mov rax, qword[worldMap]
        add rax, rbx
        mov qword[r12 + 8], rax
        call _Z7rtlRandv
        and eax, 1
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea eax, [2*rcx - 1]
        mov dword[r12 + 16], eax
        call _Z7rtlRandv
        mov ecx, dword[mapSizeX]
        mov edx, ecx
        neg edx
        test al, 1
        cmovne edx, ecx
        mov dword[r12 + 20], edx
        mov qword[rbp - 48], r12
        mov rdi, r14
        mov rsi, r15
        call _ZN7MCArrayIP13CGenericEnemyE3AddERKS1_
        mov rax, qword[worldMap]
        mov byte[rax + rbx], 2
        inc r13d
        jmp xonix_LBB57_11
xonix_LBB57_12:
        xor r13d, r13d
        lea r15, [rbp - 48]
xonix_LBB57_13:
        cmp r13d, ebx
        jg xonix_LBB57_20
xonix_LBB57_14:
        call _Z7rtlRandv
        mov ecx, dword[mapSizeY]
        imul ecx, dword[mapSizeX]
        xor edx, edx
        div ecx
        mov rax, qword[worldMap]
        movsxd r14, edx
        cmp byte[rax + r14], 0
        jne xonix_LBB57_14
        push 24
        pop rdi
        call _ZL8allocatem
        mov r12, rax
        and qword[rax + 16], 0
        lea rax, [_ZTV11CSpaceEnemy+16]
        mov qword[r12], rax
        mov rax, qword[worldMap]
        add rax, r14
        mov qword[r12 + 8], rax
        call _Z7rtlRandv
        and eax, 1
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea eax, [2*rcx - 1]
        mov dword[r12 + 16], eax
        call _Z7rtlRandv
        mov ecx, dword[mapSizeX]
        mov edx, ecx
        neg edx
        test al, 1
        cmovne edx, ecx
        mov dword[r12 + 20], edx
        mov qword[rbp - 48], r12
        lea rdi, [mapEnemies]
        mov rsi, r15
        call _ZN7MCArrayIP13CGenericEnemyE3AddERKS1_
        mov rax, qword[worldMap]
        mov byte[rax + r14], 3
        inc r13d
        jmp xonix_LBB57_13
xonix_LBB57_20:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z15kos_GetButtonIDRj:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL9button_id]
        mov dword[rdi], eax
        mov al, 1
        pop rbp
        ret
_Z9kos_Pausej:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call _ZL5flushv
        mov edx, ebx
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
_Z15DrawEntryScreenv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov edx, dword[wndSizeX]
        dec edx
        mov ecx, dword[wndSizeY]
        dec ecx
        lea rax, [MainWindowTitle]
        mov qword[rsp + 16], rax
        push 100
        pop rdi
        mov esi, edi
        xor r9d, r9d
        call _Z23kos_DefineAndDrawWindowiiiiiiiiPKc
        test byte[process_info], 6
        je xonix_LBB60_2
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xonix_LBB60_2:
        lea r8, [menuStr1]
        push 7
        pop r14
        push 11
        pop rsi
        push 16
        pop r15
        push 13
        pop rbx
        mov edi, r14d
        mov edx, r15d
        mov ecx, 1244946
        mov r9d, ebx
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [menuStr2]
        push 27
        pop rsi
        mov edi, r14d
        mov edx, r15d
        mov ecx, 1244946
        mov r9d, r14d
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [menuStr3]
        push 59
        pop rsi
        push 40
        pop r9
        mov edi, r14d
        mov edx, r15d
        mov ecx, 13696786
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [menuStr4]
        push 75
        pop rsi
        push 35
        pop r9
        mov edi, r14d
        mov edx, r15d
        mov ecx, 13696786
        call _Z21kos_WriteTextToWindowiiijPKci
        lea rax, [worldSizeStr]
        lea rsi, [rbp - 96]
        mov qword[rsi], rax
        mov eax, dword[mapSizeX]
        mov dword[rsi + 8], eax
        mov eax, dword[mapSizeY]
        mov dword[rsi + 12], eax
        lea r13, [rbp - 160]
        mov rdi, r13
        call _Z7sprintkPcPK6PRINTK
        mov rdi, r13
        call strlen
        push 91
        pop rsi
        mov edi, r14d
        mov edx, r15d
        mov ecx, 1229008
        mov r8, r13
        mov r9d, eax
        call _Z21kos_WriteTextToWindowiiijPKci
        push 88
        pop r14
        push 3
        pop r8
        mov edi, 336
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiiij
        lea rdi, [bmPMButton+36]
        push 6
        pop r12
        push 2
        pop r15
        push 94
        pop r8
        mov esi, r12d
        mov edx, r15d
        mov ecx, 340
        call _Z12kos_PutImagePK3RGBiiii
        lea r13, [bmPMButton]
        mov edi, 350
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, r15d
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiiij
        push 92
        pop r8
        mov rdi, r13
        mov esi, r12d
        mov edx, r12d
        mov ecx, 354
        call _Z12kos_PutImagePK3RGBiiii
        mov edi, 367
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        push 7
        pop r8
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiiij
        lea rdi, [bmPMButton+36]
        mov esi, r12d
        mov edx, r15d
        mov ecx, 371
        push 94
        pop r8
        call _Z12kos_PutImagePK3RGBiiii
        mov edi, 381
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, r12d
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiiij
        mov rdi, r13
        mov esi, r12d
        mov edx, r12d
        mov ecx, 385
        push 92
        pop r8
        call _Z12kos_PutImagePK3RGBiiii
        lea rax, [mainLoopDelayStr]
        lea rsi, [rbp - 96]
        mov qword[rsi], rax
        push 21
        pop rax
        sub eax, dword[loopDelay]
        mov dword[rsi + 8], eax
        lea r14, [rbp - 160]
        mov rdi, r14
        call _Z7sprintkPcPK6PRINTK
        mov rdi, r14
        call strlen
        push 107
        pop rsi
        push 7
        pop rdi
        push 16
        pop rdx
        mov ecx, 1229008
        mov r8, r14
        mov r9d, eax
        call _Z21kos_WriteTextToWindowiiijPKci
        push 105
        pop r14
        push 5
        pop r8
        mov edi, 367
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiiij
        push 111
        pop r8
        lea rdi, [bmPMButton+36]
        mov esi, r12d
        push 2
        pop rdx
        mov ecx, 371
        call _Z12kos_PutImagePK3RGBiiii
        push 4
        pop r8
        mov edi, 381
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiiij
        push 109
        pop r8
        mov rdi, r13
        mov esi, r12d
        mov edx, r12d
        mov ecx, 385
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12kos_PutImagePK3RGBiiii
_Z23kos_DefineAndDrawWindowiiiiiiiiPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, r9d
        mov eax, esi
        mov r8d, edi
        mov r14, qword[rbp + 32]
        mov edi, edx
        mov esi, ecx
        mov edx, r8d
        mov ecx, eax
        call _ZL6resizeiiii
        test r14, r14
        je xonix_LBB61_2
        mov rdi, r14
        call _Z20kos_SetWindowCaptionPKc
xonix_LBB61_2:
        and dword[_ZL2nb], 0
        mov edx, dword[_ZL1w]
        mov ecx, dword[_ZL1h]
        xor edi, edi
        xor esi, esi
        mov r8d, ebx
        pop rbx
        pop r14
        pop rbp
        jmp _Z11kos_DrawBariiiij
_Z21kos_WriteTextToWindowiiijPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ebx, r9d
        mov qword[rbp - 56], r8
        mov dword[rbp - 48], ecx
        mov r15d, edx
        mov dword[rbp - 44], esi
        mov r13d, edi
        call glyphs
        mov rdx, rbx
        lea rcx, [rax + 2304]
        xor r12d, r12d
        cmp r15d, 16
        push 9
        pop rbx
        cmove ebx, r15d
        sete r12b
        cmovne rcx, rax
        mov qword[rbp - 72], rcx
        test r15b, r15b
        jns xonix_LBB62_2
        mov rdi, qword[rbp - 56]
        call strlen
        mov rdx, rax
xonix_LBB62_2:
        lea eax, [2*r12 + 6]
        xor esi, esi
        test edx, edx
        cmovle edx, esi
        movsxd rcx, dword[rbp - 44]
        mov qword[rbp - 96], rcx
        mov ecx, ebx
        mov qword[rbp - 64], rcx
        push 1
        pop r9
        mov qword[rbp - 80], rdx
xonix_LBB62_3:
        cmp rsi, rdx
        je xonix_LBB62_16
        mov rcx, qword[rbp - 56]
        movzx r10d, byte[rcx + rsi]
        test r10, r10
        je xonix_LBB62_16
        mov qword[rbp - 88], rsi
        imul r10, qword[rbp - 64]
        add r10, qword[rbp - 72]
        mov r11d, dword[rbp - 44]
        xor r12d, r12d
xonix_LBB62_6:
        cmp r12, qword[rbp - 64]
        je xonix_LBB62_17
        mov rcx, qword[rbp - 96]
        lea rbx, [r12 + rcx]
        movsxd rcx, dword[_ZL1h]
        cmp rbx, rcx
        jge xonix_LBB62_17
        xor ecx, ecx
xonix_LBB62_9:
        cmp eax, ecx
        je xonix_LBB62_11
        lea edi, [rcx + r13]
        mov esi, dword[_ZL1w]
        cmp edi, esi
        jge xonix_LBB62_11
        mov edx, edi
        or edx, ebx
        js xonix_LBB62_15
        mov edx, 128
        shr edx, cl
        mov r8d, r9d
        shl r8d, cl
        cmp r15d, 16
        movzx r14d, byte[r10 + r12]
        cmove r8d, edx
        test r8d, r14d
        je xonix_LBB62_15
        imul esi, r11d
        add edi, esi
        movsxd rdx, edi
        mov esi, dword[rbp - 48]
        mov rdi, 4301258752
        mov dword[rdi + 4*rdx], esi
xonix_LBB62_15:
        inc ecx
        jmp xonix_LBB62_9
xonix_LBB62_11:
        inc r12
        inc r11d
        jmp xonix_LBB62_6
xonix_LBB62_17:
        mov rsi, qword[rbp - 88]
        inc rsi
        add r13d, eax
        mov rdx, qword[rbp - 80]
        jmp xonix_LBB62_3
xonix_LBB62_16:
        mov byte[_ZL5dirty], 1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z7sprintkPcPK6PRINTK:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov rax, qword[rsi]
        xor r14d, r14d
xonix_LBB63_1:
        movzx ecx, byte[rax]
        cmp ecx, 37
        je xonix_LBB63_4
        test ecx, ecx
        je xonix_LBB63_3
        jmp xonix_LBB63_7
xonix_LBB63_4:
        lea r15, [rax + 1]
        mov dl, byte[rax + 1]
        cmp dl, 85
        sete sil
        cmp r14d, 11
        setb r8b
        and r8b, sil
        cmp r8b, 1
        jne xonix_LBB63_6
        mov eax, r14d
        inc r14d
        mov esi, dword[rbx + 4*rax + 8]
        xor edx, edx
        call _ZL6digitsPcji
        mov rdi, rax
        jmp xonix_LBB63_8
xonix_LBB63_6:
        cmp dl, 37
        cmove rax, r15
xonix_LBB63_7:
        mov byte[rdi], cl
        inc rdi
        mov r15, rax
xonix_LBB63_8:
        inc r15
        mov rax, r15
        jmp xonix_LBB63_1
xonix_LBB63_3:
        mov byte[rdi], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
xonix_LBB64_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne xonix_LBB64_1
        pop rbp
        ret
_Z16kos_DefineButtoniiiiij:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2nb]
        cmp rax, 11
        jg xonix_LBB65_2
        lea r10d, [rax + 1]
        mov dword[_ZL2nb], r10d
        imul rax, rax, 20
        lea r10, [_ZL7buttons]
        mov dword[rax + r10], edi
        mov dword[rax + r10 + 4], esi
        mov dword[rax + r10 + 8], edx
        mov dword[rax + r10 + 12], ecx
        mov dword[rax + r10 + 16], r8d
xonix_LBB65_2:
        mov r8d, r9d
        pop rbp
        jmp _Z11kos_DrawBariiiij
_Z22kos_WindowRedrawStatusi:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        jne xonix_LBB66_1
        pop rbp
        jmp _ZL5flushv
xonix_LBB66_1:
        pop rbp
        ret
_Z15kos_ProcessInfoP12sProcessInfoi:
        push rbp
        mov rbp, rsp
        and word[rdi], 0
        pop rbp
        ret
_Z15DrawTop10Windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rax, [Top10WndTitle]
        mov qword[rsp + 16], rax
        push 100
        pop rdi
        mov esi, edi
        xor edx, edx
        xor ecx, ecx
        xor r9d, r9d
        call _Z23kos_DefineAndDrawWindowiiiiiiiiPKc
        test byte[process_info], 6
        je xonix_LBB68_1
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xonix_LBB68_1:
        push 2
        pop rbx
        lea r14, [heroTbl]
        xor r12d, r12d
        push 8
        pop r13
        push 111
        pop r15
xonix_LBB68_2:
        mov eax, dword[enterName]
        cmp r12, 10
        je xonix_LBB68_6
        mov ecx, 65280
        cmp r12, rax
        je xonix_LBB68_5
        mov ecx, 16777215
xonix_LBB68_5:
        push 5
        pop rdi
        mov esi, ebx
        xor edx, edx
        mov r8, r14
        push 12
        pop r9
        call _Z21kos_WriteTextToWindowiiijPKci
        mov edi, dword[r14 + 12]
        mov esi, r13d
        mov edx, r15d
        mov ecx, ebx
        mov r8d, 16777045
        call _Z25kos_DisplayNumberToWindowjjiijib
        inc r12
        add ebx, 10
        add r14, 16
        jmp xonix_LBB68_2
xonix_LBB68_6:
        test eax, eax
        lea rcx, [top10str1]
        lea r8, [top10str2]
        cmovns r8, rcx
        shr eax, 31
        lea r9d, [rax + 2*rax]
        add r9d, 16
        push 5
        pop rdi
        push 106
        pop rsi
        push 16
        pop rdx
        mov ecx, 1073360
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z21kos_WriteTextToWindowiiijPKci
_Z12drawWorldMapv:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov edx, dword[wndSizeX]
        dec edx
        mov ecx, dword[wndSizeY]
        dec ecx
        and qword[rsp + 16], 0
        push 100
        pop rdi
        mov esi, edi
        xor r9d, r9d
        call _Z23kos_DefineAndDrawWindowiiiiiiiiPKc
        call _Z14drawWndTitleGov
        add rsp, 32
        pop rbp
        jmp _Z19drawWorldMapForFlipv
_Z19drawWorldMapForFlipv:
        test byte[process_info], 6
        je xonix_LBB70_1
        ret
xonix_LBB70_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor eax, eax
        mov r13, qword[worldMap]
        push 8
        pop rbx
xonix_LBB70_2:
        cmp eax, dword[mapSizeY]
        jge xonix_LBB70_7
        mov qword[rbp - 48], rax
        lea r14d, [8*rax]
        xor r12d, r12d
        xor r15d, r15d
xonix_LBB70_4:
        cmp r12d, dword[mapSizeX]
        jge xonix_LBB70_6
        movzx eax, byte[r13 + r12]
        lea rcx, [mapColours]
        mov rdi, qword[rcx + 8*rax]
        mov esi, ebx
        mov edx, ebx
        mov ecx, r15d
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        add r15d, 8
        inc r12
        jmp xonix_LBB70_4
xonix_LBB70_6:
        mov rax, qword[rbp - 48]
        inc eax
        add r13, r12
        jmp xonix_LBB70_2
xonix_LBB70_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
xonix_LBB71_1:
        cmp rdx, rcx
        je xonix_LBB71_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp xonix_LBB71_1
xonix_LBB71_2:
        pop rbp
        ret
        align 2
_ZN7MCArrayIP13CGenericEnemyE3AddERKS1_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 16]
        movsxd rcx, dword[rdi + 20]
        cmp eax, ecx
        jge xonix_LBB72_2
        mov r15, qword[rbx + 8]
        jmp xonix_LBB72_6
xonix_LBB72_2:
        cmp ecx, -64
        lea rax, [8*rcx + 512]
        push -1
        pop rdi
        cmovge rdi, rax
        call _ZL8allocatem
        mov r15, rax
        movsxd r13, dword[rbx + 20]
        test r13, r13
        jle xonix_LBB72_5
        mov r12, qword[rbx + 8]
        mov rdx, r13
        shl rdx, 3
        mov rdi, r15
        mov rsi, r12
        call memcpy
        test r12, r12
        je xonix_LBB72_5
        mov rdi, r12
        call _ZdlPv
        mov r13d, dword[rbx + 20]
xonix_LBB72_5:
        add r13d, 64
        mov dword[rbx + 20], r13d
        mov qword[rbx + 8], r15
        mov eax, dword[rbx + 16]
xonix_LBB72_6:
        cdqe
        lea rdi, [r15 + 8*rax]
        push 8
        pop rdx
        mov rsi, r14
        call memcpy
        mov eax, dword[rbx + 16]
        inc eax
        mov dword[rbx + 16], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z25kos_DisplayNumberToWindowjjiijib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov edx, esi
        mov esi, edi
        lea r12, [rbp - 44]
        mov rdi, r12
        call _ZL6digitsPcji
        mov rdi, r12
        call strlen
        mov edi, r15d
        mov esi, r14d
        xor edx, edx
        mov ecx, ebx
        mov r8, r12
        mov r9d, eax
        call _Z21kos_WriteTextToWindowiiijPKci
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
memmove:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp rdi, rsi
        jbe xonix_LBB74_4
        mov rax, rdx
xonix_LBB74_2:
        sub rax, 1
        jb xonix_LBB74_5
        mov cl, byte[rsi + rdx - 1]
        mov byte[rbx + rdx - 1], cl
        mov rdx, rax
        jmp xonix_LBB74_2
xonix_LBB74_4:
        mov rdi, rbx
        call memcpy
xonix_LBB74_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL8allocatem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[_ZL4heap]
        test rax, rax
        jne xonix_LBB75_3
        push 13
        pop rdi
        push 36
        pop rsi
        mov edx, 1048576
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js xonix_LBB75_11
        mov qword[_ZL4heap], rax
        mov qword[rax], 1048544
xonix_LBB75_3:
        add rbx, 15
        and rbx, -16
xonix_LBB75_4:
        test rax, rax
        je xonix_LBB75_11
        cmp byte[rax + 16], 0
        jne xonix_LBB75_10
        mov rdx, qword[rax]
        mov rcx, rdx
        sub rcx, rbx
        jae xonix_LBB75_7
xonix_LBB75_10:
        mov rax, qword[rax + 8]
        jmp xonix_LBB75_4
xonix_LBB75_7:
        lea rsi, [rbx + 48]
        cmp rdx, rsi
        jb xonix_LBB75_9
        lea rdx, [rax + rbx]
        add rdx, 32
        add rcx, -32
        mov qword[rdx], rcx
        mov byte[rdx + 16], 0
        mov rcx, qword[rax + 8]
        mov qword[rdx + 8], rcx
        mov qword[rax], rbx
        mov qword[rax + 8], rdx
xonix_LBB75_9:
        mov byte[rax + 16], 1
        add rax, 32
        add rsp, 8
        pop rbx
        pop rbp
        ret
xonix_LBB75_11:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
_ZdlPv:
        test rdi, rdi
        je xonix_LBB76_9
        push rbp
        mov rbp, rsp
        mov byte[rdi - 16], 0
        mov rax, qword[_ZL4heap]
xonix_LBB76_2:
        test rax, rax
        je xonix_LBB76_8
        mov rcx, qword[rax + 8]
        test rcx, rcx
        je xonix_LBB76_8
        cmp byte[rax + 16], 0
        jne xonix_LBB76_5
        cmp byte[rcx + 16], 0
        jne xonix_LBB76_5
        mov rdx, qword[rcx]
        mov rsi, qword[rax]
        add rdx, rsi
        add rdx, 32
        mov qword[rax], rdx
        mov rcx, qword[rcx + 8]
        mov qword[rax + 8], rcx
        jmp xonix_LBB76_2
xonix_LBB76_5:
        mov rax, rcx
        jmp xonix_LBB76_2
xonix_LBB76_8:
        pop rbp
xonix_LBB76_9:
        ret
_ZdlPvm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
_Z8rtlSrandj:
        push rbp
        mov rbp, rsp
        cmp edi, 1
        adc edi, 0
        mov dword[_ZL4seed], edi
        pop rbp
        ret
_Z18kos_GetSystemClockv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp clock_ticks
_Z20kos_FileSystemAccessP11kosFileInfo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        lea rdx, [rdi + 24]
        cmp dword[rdi], 0
        je xonix_LBB80_1
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js xonix_LBB80_4
        mov rdx, qword[r14 + 16]
        mov ecx, dword[r14 + 12]
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        jne xonix_LBB80_7
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
xonix_LBB80_7:
        test rbx, rbx
        jns xonix_LBB80_9
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp xonix_LBB80_9
xonix_LBB80_1:
        push 4
        pop rdi
        mov rsi, rdx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        js xonix_LBB80_9
        mov rdx, qword[r14 + 16]
        mov ecx, dword[r14 + 12]
        push 5
        pop rdi
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov r15, rax
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov eax, dword[r14 + 12]
        xor ebx, ebx
        cmp r15, rax
        setne bl
        neg rbx
        jmp xonix_LBB80_9
xonix_LBB80_4:
        mov rbx, rax
xonix_LBB80_9:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL6resizeiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, ecx
        lea r15d, [rdi - 9]
        lea ebx, [rsi - 28]
        mov eax, dword[_ZL1w]
        cmp r15d, eax
        jne xonix_LBB81_2
        cmp ebx, dword[_ZL1h]
        je xonix_LBB81_6
xonix_LBB81_2:
        add edi, -778
        cmp edi, -768
        setb cl
        add esi, -477
        cmp esi, -448
        setb sil
        or sil, cl
        je xonix_LBB81_3
xonix_LBB81_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
xonix_LBB81_3:
        shl r14d, 16
        add r14d, edx
        test eax, eax
        je xonix_LBB81_5
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea ecx, [rax - 1572864]
        test rax, rax
        cmovns r14d, ecx
xonix_LBB81_5:
        mov dword[_ZL1w], r15d
        mov dword[_ZL1h], ebx
        shl ebx, 16
        add ebx, r15d
        movsxd rcx, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp native_call
_Z11kos_DrawBariiiij:
        push rbp
        mov rbp, rsp
        add edx, edi
        mov eax, dword[_ZL1w]
        cmp edx, eax
        cmovge edx, eax
        add ecx, esi
        mov eax, dword[_ZL1h]
        cmp ecx, eax
        cmovge ecx, eax
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        test edi, edi
        cmovg eax, edi
        mov rdi, 4301258752
xonix_LBB82_1:
        mov r9, rax
        cmp esi, ecx
        jge xonix_LBB82_5
        jmp xonix_LBB82_2
xonix_LBB82_4:
        movsxd r10, dword[_ZL1w]
        movsxd r11, esi
        imul r11, r10
        add r11, r9
        mov dword[rdi + 4*r11], r8d
        inc r9
xonix_LBB82_2:
        cmp r9d, edx
        jl xonix_LBB82_4
        inc esi
        jmp xonix_LBB82_1
xonix_LBB82_5:
        mov byte[_ZL5dirty], 1
        pop rbp
        ret
_ZL5flushv:
        mov edi, dword[_ZL1w]
        test edi, edi
        setne al
        and al, byte[_ZL5dirty]
        mov esi, dword[_ZL1h]
        test esi, esi
        setne cl
        and cl, al
        cmp cl, 1
        jne xonix_LBB83_2
        push rbp
        mov rbp, rsp
        call present
        mov byte[_ZL5dirty], 0
        pop rbp
xonix_LBB83_2:
        ret
_ZL6digitsPcji:
        push rbp
        mov rbp, rsp
        sub rsp, 12
        mov ecx, edx
        xor r9d, r9d
        push 10
        pop r8
xonix_LBB84_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rbp + r9 - 12], dl
        inc r9
        cmp esi, 9
        mov esi, eax
        ja xonix_LBB84_1
        cmp ecx, 10
        cmovl r8d, ecx
        movsxd rax, r9d
        lea rcx, [r9 + rbp]
        add rcx, -12
xonix_LBB84_3:
        cmp r8d, eax
        jle xonix_LBB84_4
        mov byte[rcx], 48
        inc rax
        inc rcx
        jmp xonix_LBB84_3
xonix_LBB84_4:
        mov rcx, rax
xonix_LBB84_5:
        sub rcx, 1
        jb xonix_LBB84_7
        mov al, byte[rbp + rax - 13]
        mov byte[rdi], al
        inc rdi
        mov rax, rcx
        jmp xonix_LBB84_5
xonix_LBB84_7:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 12
        pop rbp
        ret
_Z11kos_ExitAppv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [_ZL10exit_hooks]
xonix_LBB85_1:
        movsxd rax, dword[_ZL10hook_count]
        test rax, rax
        je xonix_LBB85_3
        lea rcx, [rax - 1]
        mov dword[_ZL10hook_count], ecx
        call qword[rbx + 8*rax - 8]
        jmp xonix_LBB85_1
xonix_LBB85_3:
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
xonix_main:
        push rbp
        mov rbp, rsp
        call _Z18kos_GetSystemClockv
        cmp eax, 1
        adc eax, 0
        mov dword[_ZL4seed], eax
        mov byte[_ZL6redraw], 1
        call _Z8kos_Mainv
        call _Z11kos_ExitAppv
        align 2
_ZN10CWallEnemyD0Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
        align 2
_ZN13CGenericEnemyD2Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 2
_ZN11CSpaceEnemyD0Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
        align 2
_ZN7MCArrayI8sMapDiffE3AddERKS0_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 16]
        movsxd rcx, dword[rdi + 20]
        cmp eax, ecx
        jge xonix_LBB90_2
        mov r15, qword[rbx + 8]
        jmp xonix_LBB90_6
xonix_LBB90_2:
        mov rax, rcx
        shl rax, 4
        add rax, 1024
        cmp ecx, -64
        push -1
        pop rdi
        cmovge rdi, rax
        call _ZL8allocatem
        mov r15, rax
        movsxd r13, dword[rbx + 20]
        test r13, r13
        jle xonix_LBB90_5
        mov r12, qword[rbx + 8]
        mov rdx, r13
        shl rdx, 4
        mov rdi, r15
        mov rsi, r12
        call memcpy
        test r12, r12
        je xonix_LBB90_5
        mov rdi, r12
        call _ZdlPv
        mov r13d, dword[rbx + 20]
xonix_LBB90_5:
        add r13d, 64
        mov dword[rbx + 20], r13d
        mov qword[rbx + 8], r15
        mov eax, dword[rbx + 16]
xonix_LBB90_6:
        movsxd rdi, eax
        shl rdi, 4
        add rdi, r15
        push 16
        pop rdx
        mov rsi, r14
        call memcpy
        mov eax, dword[rbx + 16]
        inc eax
        mov dword[rbx + 16], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2
_ZN11hiScoreFileD2Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 2
_ZN11hiScoreFileD0Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
_GLOBAL__sub_I_game.cpp:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        lea r14, [heroTbl]
xonix_LBB93_1:
        lea rdi, [r14 + rbx]
        call _ZN11hiScoreHeroC2Ev
        add rbx, 16
        cmp rbx, 160
        jne xonix_LBB93_1
        lea rcx, [_ZTV7MCArrayIPhE+16]
        mov qword[fillList], rcx
        xorps xmm0, xmm0
        movups dqword[fillList+8], xmm0
        movsxd rsi, dword[_ZL10hook_count]
        push 16
        pop rax
        mov edx, eax
        cmp rsi, 16
        je xonix_LBB93_4
        lea edx, [rsi + 1]
        mov dword[_ZL10hook_count], edx
        lea rdi, [_ZL10exit_hooks]
        lea r8, [__dtor_fillList]
        mov qword[rdi + 8*rsi], r8
xonix_LBB93_4:
        movups dqword[mapDiffList+8], xmm0
        lea rsi, [_ZTV8CMapDiff+16]
        mov qword[mapDiffList], rsi
        mov esi, eax
        cmp edx, 16
        je xonix_LBB93_6
        lea esi, [rdx + 1]
        mov dword[_ZL10hook_count], esi
        movsxd rdx, edx
        lea rdi, [_ZL10exit_hooks]
        lea r8, [__dtor_mapDiffList]
        mov qword[rdi + 8*rdx], r8
xonix_LBB93_6:
        mov qword[sTrackList], rcx
        movups dqword[sTrackList+8], xmm0
        cmp esi, 16
        je xonix_LBB93_8
        lea eax, [rsi + 1]
        mov dword[_ZL10hook_count], eax
        movsxd rcx, esi
        lea rdx, [_ZL10exit_hooks]
        lea rsi, [__dtor_sTrackList]
        mov qword[rdx + 8*rcx], rsi
xonix_LBB93_8:
        lea rcx, [_ZTV7MCArrayIP13CGenericEnemyE+16]
        mov qword[mapEnemies], rcx
        movups dqword[mapEnemies+8], xmm0
        cmp eax, 16
        je xonix_LBB93_10
        lea ecx, [rax + 1]
        mov dword[_ZL10hook_count], ecx
        cdqe
        lea rcx, [_ZL10exit_hooks]
        lea rdx, [__dtor_mapEnemies]
        mov qword[rcx + 8*rax], rdx
xonix_LBB93_10:
        pop rbx
        pop r14
        pop rbp
        ret
xonix_L_str_5:
        db 120,111,110,105,120,46,116,49,48,0
        align 8
_ZTV10CWallEnemy:
        dq 0
        dq 0
        dq _ZN13CGenericEnemyD2Ev
        dq _ZN10CWallEnemyD0Ev
        dq _ZN10CWallEnemy4MoveEv
        align 8
_ZTV11CSpaceEnemy:
        dq 0
        dq 0
        dq _ZN13CGenericEnemyD2Ev
        dq _ZN11CSpaceEnemyD0Ev
        dq _ZN11CSpaceEnemy4MoveEv
        align 8
_ZTV8CMapDiff:
        dq 0
        dq 0
        dq _ZN8CMapDiff3AddERK8sMapDiff
        align 8
_ZTV7MCArrayI8sMapDiffE:
        dq 0
        dq 0
        dq _ZN7MCArrayI8sMapDiffE3AddERKS0_
        align 8
_ZTV11hiScoreFile:
        dq 0
        dq 0
        dq _ZN11hiScoreFileD2Ev
        dq _ZN11hiScoreFileD0Ev
        align 8
_ZTV7MCArrayIPhE:
        dq 0
        dq 0
        dq _ZN7MCArrayIPhE3AddERKS0_
        align 8
_ZTV7MCArrayIP13CGenericEnemyE:
        dq 0
        dq 0
        dq _ZN7MCArrayIP13CGenericEnemyE3AddERKS1_
align 16
xonix_initial:
        align 16
        bmEmpty = xonix_rw + ($ - xonix_initial)
        db 16
        db 16
        db 32
        db 32
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 32
        db 32
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 32
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 32
        db 32
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 32
        db 16
        align 16
        bmHero = xonix_rw + ($ - xonix_initial)
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        align 16
        bmSuperHero = xonix_rw + ($ - xonix_initial)
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 176
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 176
        db 32
        db 87
        db 144
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 208
        db 32
        db 87
        db 208
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 176
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 208
        db 32
        db 87
        db 176
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 176
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        db 144
        db 32
        db 87
        align 16
        bmEnemy1 = xonix_rw + ($ - xonix_initial)
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 224
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 192
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        db 32
        db 32
        db 160
        align 16
        bmEnemy2 = xonix_rw + ($ - xonix_initial)
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 192
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 192
        db 32
        db 128
        db 160
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 224
        db 32
        db 128
        db 224
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 192
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 224
        db 32
        db 128
        db 192
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 192
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        db 32
        db 128
        db 160
        align 16
        bmWall = xonix_rw + ($ - xonix_initial)
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        align 16
        bmTrack = xonix_rw + ($ - xonix_initial)
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 240
        db 16
        db 16
        db 240
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        align 16
        bmSuperTrack = xonix_rw + ($ - xonix_initial)
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 208
        db 16
        db 83
        db 208
        db 16
        db 83
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        align 16
        bmFlip = xonix_rw + ($ - xonix_initial)
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        db 240
        db 240
        db 240
        db 16
        db 16
        db 16
        align 16
        bmBonus1 = xonix_rw + ($ - xonix_initial)
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 12
        db 140
        db 12
        db 12
        db 140
        db 12
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 12
        db 140
        db 12
        db 12
        db 140
        db 12
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 68
        db 172
        db 68
        db 68
        db 172
        db 68
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        align 16
        bmBonus2 = xonix_rw + ($ - xonix_initial)
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 20
        db 20
        db 212
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 20
        db 20
        db 212
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 255
        db 255
        db 255
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 20
        db 20
        db 212
        db 20
        db 20
        db 212
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 204
        db 204
        db 204
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        db 170
        align 16
        bmPMButton = xonix_rw + ($ - xonix_initial)
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 3 dup 0
        db 3 dup 0
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 3 dup 0
        db 3 dup 0
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 3 dup 0
        db 3 dup 0
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        db 3 dup 0
        db 3 dup 0
        db 204
        db 204
        db 204
        db 204
        db 204
        db 204
        align 16
        MainWindowTitle = xonix_rw + ($ - xonix_initial)
        db 88,79,78,73,88,32,40,67,41,32,77,77,86,73,32,98,121,32,82,97,98,105,100,32,82,97,98,98,105,116,0
        Top10WndTitle = xonix_rw + ($ - xonix_initial)
        db 84,111,112,32,49,48,0
        align 16
        goWndTitle = xonix_rw + ($ - xonix_initial)
        db 76,101,118,101,108,32,37,85,44,32,99,111,109,112,108,101,116,101,100,32,37,85,37,37,44,32,108,105,118,101,115,58,32,37,85,44,32,115,99,111,114,101,115,58,32,37,85,0
        align 16
        goWndTitleSuperHero = xonix_rw + ($ - xonix_initial)
        db 76,101,118,101,108,32,37,85,44,32,99,111,109,112,108,101,116,101,100,32,37,85,37,37,44,32,108,105,118,101,115,58,32,37,85,44,32,115,99,111,114,101,115,58,32,37,85,44,32,115,117,112,101,114,104,101,114,111,58,32,37,85,37,37,0
        menuStr1 = xonix_rw + ($ - xonix_initial)
        db 49,46,32,83,116,97,114,116,32,103,97,109,101,0
        menuStr2 = xonix_rw + ($ - xonix_initial)
        db 50,46,32,69,120,105,116,0
        align 16
        menuStr3 = xonix_rw + ($ - xonix_initial)
        db 67,111,110,116,114,111,108,58,32,65,82,82,79,87,83,32,45,32,100,105,114,101,99,116,105,111,110,32,111,102,32,109,111,118,101,109,101,110,116,46,0
        align 16
        menuStr4 = xonix_rw + ($ - xonix_initial)
        db 83,80,65,67,69,32,45,32,112,97,117,115,101,44,32,69,83,67,32,45,32,108,101,97,118,101,32,116,111,32,109,101,110,117,46,0
        thatsAllStr = xonix_rw + ($ - xonix_initial)
        db 71,97,109,101,32,102,105,110,105,115,104,101,100,46,0
        align 16
        worldSizeStr = xonix_rw + ($ - xonix_initial)
        db 70,105,101,108,100,32,115,105,122,101,32,37,85,32,120,32,37,85,32,99,101,108,108,115,46,0
        mainLoopDelayStr = xonix_rw + ($ - xonix_initial)
        db 83,112,101,101,100,32,37,85,0
        align 16
        top10str1 = xonix_rw + ($ - xonix_initial)
        db 69,110,116,101,114,32,45,32,110,97,109,101,32,79,107,46,0
        align 16
        top10str2 = xonix_rw + ($ - xonix_initial)
        db 69,83,67,32,45,32,108,101,97,118,101,32,116,111,32,109,101,110,117,0
        beep1 = xonix_rw + ($ - xonix_initial)
        db 144,51,0
        align 4
        mapSizeX = xonix_rw + ($ - xonix_initial)
        dd 64
        align 4
        mapSizeY = xonix_rw + ($ - xonix_initial)
        dd 32
        align 4
        loopDelay = xonix_rw + ($ - xonix_initial)
        dd 12
        align 4
        currentLevel = xonix_rw + ($ - xonix_initial)
        dd 1
        align 4
        currentHero = xonix_rw + ($ - xonix_initial)
        dd 1
        align 4
        currentTrack = xonix_rw + ($ - xonix_initial)
        dd 5
        align 4
        enterName = xonix_rw + ($ - xonix_initial)
        dd 4294967295
        align 16
        mapColours = xonix_rw + ($ - xonix_initial)
        dq bmEmpty
        dq bmHero
        dq bmEnemy1
        dq bmEnemy2
        dq bmWall
        dq bmTrack
        dq bmFlip
        dq bmBonus1
        dq bmBonus2
        dq bmSuperHero
        dq bmSuperTrack
        dq 0
        align 16
        _ZL10kosExePath = xonix_rw + ($ - xonix_initial)
        db 47,80,82,79,71,82,65,77,83,47,88,79,78,73,88,46,66,73,78,0
xonix_initial_end:
align 8
xonix_constructors:
        align 8
        dq _GLOBAL__sub_I_game.cpp
xonix_constructors_end:
virtual at xonix_bss
        align 16
top10FilePath:
        rb 256
        align 16
heroTbl:
        rb 160
        align 8
top10Heroes:
        dq 0
        align 2
process_info:
        rb 2
        align 16
WindowTitle:
        rb 128
        align 8
heroPtr:
        dq 0
        align 4
heroDX:
        dd 0
        align 4
heroDY:
        dd 0
        align 4
lastMoveDirection:
        dd 0
        align 8
worldMap:
        dq 0
        align 4
wndSizeX:
        dd 0
        align 4
wndSizeY:
        dd 0
        align 4
appState:
        dd 0
        align 4
levelFillEdge:
        dd 0
        align 4
levelFillCount:
        dd 0
        align 4
lifeCount:
        dd 0
        align 4
flipMapCount:
        dd 0
noBonus:
        db 0
goToNextLevel:
        db 0
bonus1Set:
        db 0
bonus2Set:
        db 0
        align 4
bonus1Count:
        dd 0
        align 4
scoreCount:
        dd 0
        align 4
enterCharNdx:
        dd 0
        align 8
fillList:
        rb 24
        align 8
flipMapPtr:
        dq 0
        align 8
mapDiffList:
        rb 24
        align 8
sTrackList:
        rb 24
        align 8
mapEnemies:
        rb 24
        align 4
_ZZ13CreateFlipMapvE12lastMapSizeX:
        rb 4
        align 4
_ZZ13CreateFlipMapvE12lastMapSizeY:
        rb 4
        align 16
_ZZ14drawWndTitleGovE10prev_title:
        rb 128
        align 8
_ZL4heap:
        rb 8
        align 4
_ZL10hook_count:
        rb 4
        align 16
_ZL10exit_hooks:
        rb 128
        align 4
_ZL4seed:
        rb 4
        align 4
_ZL4mode:
        rb 4
        align 4
_ZL6redraw:
        rb 1
        align 4
_ZL2nb:
        rb 4
        align 4
_ZL1w:
        rb 4
        align 4
_ZL1h:
        rb 4
        align 4
_ZL5dirty:
        rb 1
        align 16
_ZL7buttons:
        rb 240
        align 4
_ZL9button_id:
        rb 4
        align 4
_ZL10cached_key:
        rb 4
align 16
xonix_rw:
        rb xonix_initial_end - xonix_initial
end virtual
