; SPDX-License-Identifier: GPL-2.0-only
; Adapted from network/PPPoE.inc and programs/network/pppoe by hidnplayr.
; One discovery exchange on the selected NIC. Keep the peer, on-wire SID
; and frames in the kernel. The console sees protocol IDs, never credentials.
ETH_PPP_DISCOVERY = 0x6388
ETH_PPP_SESSION = 0x6488
PPPOE_DEPTH = 16
PPP_WAIT_OFFER = 1
PPP_WAIT_SESSION = 2
PPP_ACTIVE = 3

app_h_pppoe:
        app_enter
        mov     rbp,[app_task_running]
        cmp     eax,SYSTEM_PPPOE_OPEN
        je      .open
        cmp     [pppoe_owner],rbp
        jne     .missing
        cmp     eax,SYSTEM_PPPOE_CLOSE
        je      .close
        cmp     byte [pppoe_count],0
        je      .busy
        movzx   ecx,byte [pppoe_head]
        movzx   eax,word [pppoe_events+rcx*2]
        inc     ecx
        and     ecx,PPPOE_DEPTH-1
        mov     [pppoe_head],cl
        dec     byte [pppoe_count]
        jmp     .out
.open:
        cmp     byte [net_ready],0
        je      .offline
        cmp     qword [pppoe_owner],0
        jne     .busy
        cmp     dword [pppoe_tx_size],0
        jne     .busy
        mov     [pppoe_owner],rbp
        mov     byte [pppoe_phase],PPP_WAIT_OFFER
        mov     byte [pppoe_head],0
        mov     byte [pppoe_count],0
        inc     qword [pppoe_cookie]
        lea     rdi,[pppoe_tx]
        mov     dword [rdi],-1
        mov     word [rdi+4],-1
        mov     word [rdi+12],ETH_PPP_DISCOVERY
        mov     dword [rdi+14],0x0911     ; PADI, no SID
        mov     word [rdi+18],0x1000
        mov     dword [rdi+20],0x0101     ; wildcard service
        mov     dword [rdi+24],0x08000301 ; Host-Uniq
        mov     rax,[pppoe_cookie]
        mov     [rdi+28],rax
        mov     dword [pppoe_tx_size],36
        jmp     .ok
.close:
        call    net_pppoe_release
.ok:
        xor     eax,eax
        jmp     .out
.offline:
        mov     rax,APP_ENOTREADY
        jmp     .out
.missing:
        mov     rax,APP_ENOENT
        jmp     .out
.busy:
        mov     rax,FS_EBUSY
.out:
        app_leave
        ret

; Drop pending work when the adapter goes away. Never transmit an old
; session's termination on the newly selected adapter.
net_pppoe_reset:
        mov     dword [pppoe_tx_size],0
        mov     qword [pppoe_owner],0
        mov     byte [pppoe_phase],0
        ret

; RBP process being closed, including forced process exit.
net_pppoe_release:
        cmp     [pppoe_owner],rbp
        jne     .done
        cmp     byte [pppoe_phase],PPP_ACTIVE
        jne     net_pppoe_reset
        mov     eax,[pppoe_peer]
        mov     [pppoe_tx],eax
        mov     ax,[pppoe_peer+4]
        mov     [pppoe_tx+4],ax
        mov     word [pppoe_tx+12],ETH_PPP_DISCOVERY
        mov     word [pppoe_tx+14],0xa711
        mov     ax,[pppoe_sid]
        mov     [pppoe_tx+16],ax
        mov     word [pppoe_tx+18],0
        mov     dword [pppoe_tx_size],20
        mov     byte [pppoe_phase],0
        mov     qword [pppoe_owner],0
.done:
        ret

net_pppoe_tick:
        cmp     dword [pppoe_tx_size],0
        je      .done
        cmp     byte [net_ready],0
        je      net_pppoe_reset
        app_enter
        call    net_reap_tx
        cmp     byte [net_tx_busy],0
        jne     .out
        lea     rdi,[net_tx_frame]
        lea     rsi,[pppoe_tx]
        mov     ecx,[pppoe_tx_size]
        rep     movsb
        lea     rdi,[net_tx_frame]
        call    net_tx_source
        xor     ecx,ecx
        xchg    ecx,[pppoe_tx_size]
        call    net_send
.out:
        app_leave
.done:
        ret

; R12 unicast Ethernet frame, R13D length. Clip at the PPPoE payload
; before parsing any nested length, including short frames with padding.
net_pppoe_input:
        app_enter
        cmp     qword [pppoe_owner],0
        je      .out
        cmp     r13d,20
        jb      .out
        cmp     byte [r12+14],0x11
        jne     .out
        test    byte [r12+6],1
        jnz     .out
        movzx   ebx,word [r12+18]
        xchg    bl,bh
        cmp     ebx,1494
        ja      .out
        add     ebx,20
        cmp     ebx,r13d
        ja      .out
        cmp     byte [pppoe_phase],PPP_WAIT_OFFER
        je      .discovery
        mov     eax,[r12+6]
        cmp     eax,[pppoe_peer]
        jne     .out
        mov     ax,[r12+10]
        cmp     ax,[pppoe_peer+4]
        jne     .out
        cmp     byte [pppoe_phase],PPP_ACTIVE
        jne     .discovery
        mov     ax,[r12+16]
        cmp     ax,[pppoe_sid]
        jne     .out
        cmp     word [r12+12],ETH_PPP_SESSION
        je      .session
        cmp     byte [r12+15],PPPOE_TERMINATED
        jne     .out
        mov     byte [pppoe_phase],0
        mov     dword [pppoe_tx_size],0
        mov     eax,PPPOE_TERMINATED
        jmp     .notify

.discovery:
        cmp     dword [pppoe_tx_size],0
        jne     .out
        cmp     word [r12+12],ETH_PPP_DISCOVERY
        jne     .out
        cmp     byte [pppoe_phase],PPP_WAIT_OFFER
        jne     .confirm
        cmp     byte [r12+15],PPPOE_OFFER
        jne     .out
        cmp     word [r12+16],0
        jne     .out
        jmp     .tags
.confirm:
        cmp     byte [pppoe_phase],PPP_WAIT_SESSION
        jne     .out
        cmp     byte [r12+15],PPPOE_CONFIRMED
        jne     .out
        movzx   eax,word [r12+16]
        dec     eax
        cmp     eax,65533
        ja      .out
.tags:
        xor     r14d,r14d
        lea     rsi,[r12+20]
        lea     rbp,[r12+rbx]
        lea     rdi,[pppoe_tx+20]
.next:
        mov     rcx,rbp
        sub     rcx,rsi
        jz      .validated
        cmp     ecx,4
        jb      .out
        movzx   edx,word [rsi+2]
        xchg    dl,dh
        add     edx,4
        cmp     edx,ecx
        ja      .out
        mov     ax,[rsi]
        test    ax,ax
        jnz     .tag
        cmp     edx,4
        jne     .out
        jmp     .validated
.tag:
        cmp     al,2                     ; error tags
        je      .out
        cmp     ax,0x0301
        jne     .service
        cmp     edx,12
        jne     .out
        mov     rcx,[pppoe_cookie]
        cmp     rcx,[rsi+4]
        jne     .out
        bts     r14d,0
        jc      .out
        jmp     .copy
.service:
        cmp     ax,0x0101
        jne     .other
        bts     r14d,1                  ; select the first service offered
        jnc     .copy
        jmp     .skip
.other:
        cmp     ax,0x0401               ; AC-Cookie
        je      .copy
        cmp     ax,0x1001               ; Relay-Session-Id
        je      .copy
.skip:
        add     rsi,rdx
        jmp     .next
.copy:
        mov     ecx,edx
        rep     movsb
        jmp     .next
.validated:
        cmp     r14d,3
        jne     .out
        cmp     byte [pppoe_phase],PPP_WAIT_SESSION
        je      .start
        mov     eax,[r12+6]
        mov     [pppoe_peer],eax
        mov     [pppoe_tx],eax
        mov     ax,[r12+10]
        mov     [pppoe_peer+4],ax
        mov     [pppoe_tx+4],ax
        mov     word [pppoe_tx+12],ETH_PPP_DISCOVERY
        mov     dword [pppoe_tx+14],0x1911 ; PADR
        lea     rax,[pppoe_tx]
        sub     rdi,rax
        mov     [pppoe_tx_size],edi
        lea     eax,[rdi-20]
        xchg    al,ah
        mov     [pppoe_tx+18],ax
        mov     byte [pppoe_phase],PPP_WAIT_SESSION
        mov     eax,PPPOE_OFFER
        jmp     .notify
.start:
        mov     ax,[r12+16]
        mov     [pppoe_sid],ax
        mov     byte [pppoe_phase],PPP_ACTIVE
        mov     eax,PPPOE_CONFIRMED
        jmp     .notify
.session:
        cmp     byte [r12+15],0
        jne     .out
        cmp     ebx,26
        jb      .out
        movzx   ecx,word [r12+24]
        xchg    cl,ch
        cmp     ecx,4
        jb      .out
        add     ecx,22
        cmp     ecx,ebx
        ja      .out
        movzx   eax,word [r12+20]
        xchg    al,ah
        cmp     eax,PPPOE_LCP
        je      .lcp
        cmp     eax,PPPOE_IPCP
        je      .notify
        cmp     eax,PPPOE_CCP
        je      .notify
        cmp     eax,PPPOE_CHAP
        je      .notify
        cmp     eax,PPPOE_PAP
        je      .notify
        cmp     eax,PPPOE_CBCP
        jne     .out
        jmp     .notify
.lcp:
        cmp     byte [r12+22],9
        jne     .notify
        cmp     ecx,30                  ; LCP Echo includes a magic number
        jb      .out
        cmp     dword [pppoe_tx_size],0
        jne     .notify
        mov     [pppoe_tx_size],ecx
        lea     rdi,[pppoe_tx]
        lea     rsi,[r12+6]
        movsd
        movsw
        lea     rsi,[r12+12]
        add     rdi,6
        sub     ecx,12
        rep     movsb
        mov     ecx,[pppoe_tx_size]
        sub     ecx,20
        xchg    cl,ch
        mov     [pppoe_tx+18],cx
        mov     byte [pppoe_tx+22],10
        mov     dword [pppoe_tx+26],0   ; Magic-Number was not negotiated
.notify:
        movzx   ecx,byte [pppoe_count]
        cmp     ecx,PPPOE_DEPTH
        jb      .queue
        ; A peer PADT must be observable even after a burst of control frames.
        cmp     eax,PPPOE_TERMINATED
        jne     .out
        dec     ecx
        dec     byte [pppoe_count]
.queue:
        add     cl,[pppoe_head]
        and     ecx,PPPOE_DEPTH-1
        mov     [pppoe_events+rcx*2],ax
        inc     byte [pppoe_count]
.out:
        app_leave
        ret
