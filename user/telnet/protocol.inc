; IAC parsing persists across reads. Never pass negotiated options or
; subnegotiation payloads through to the display.
telnet_byte:
        movzx   ecx,byte [parser]
        test    ecx,ecx
        jz      .text
        cmp     ecx,1
        je      .iac
        cmp     ecx,2
        je      .option
        cmp     ecx,3
        jne     .sub_iac
        cmp     al,255
        jne     .done
        mov     byte [parser],4
        ret
.sub_iac:
        mov     byte [parser],3
        cmp     al,240                 ; IAC SE ends SB
        jne     .done
.reset:
        mov     byte [parser],0
.done:
        ret
.text:
        cmp     al,255
        jne     terminal_byte
        mov     byte [parser],1
        ret
.iac:
        mov     byte [parser],0
        cmp     al,255
        je      terminal_byte           ; quoted data octet
        cmp     al,250
        jne     .neg
        mov     byte [parser],3
        ret
.neg:
        cmp     al,251
        jb      .done
        mov     [negotiation],al
        mov     byte [parser],2
        ret
.option:
        mov     byte [parser],0
        movzx   ecx,al
        movzx   eax,byte [negotiation]
        cmp     al,253
        jae     .us
        cmp     cl,1                   ; peer ECHO or SUPPRESS-GO-AHEAD
        je      .peer_allowed
        cmp     cl,3
        je      .peer_allowed
        cmp     al,251
        jne     .done
        mov     al,254                 ; DONT
        jmp     .reply
.peer_allowed:
        cmp     al,252                 ; WONT
        je      .peer_off
        bts     [remote_options],ecx
        jc      .done
        mov     al,253
        jmp     .reply
.peer_off:
        btr     [remote_options],ecx
        jnc     .done
        mov     al,254
        jmp     .reply
.us:
        cmp     cl,3                   ; only local SUPPRESS-GO-AHEAD
        je      .us_allowed
        cmp     al,253
        jne     .done
        mov     al,252                 ; WONT
        jmp     .reply
.us_allowed:
        cmp     al,254
        je      .us_off
        bts     [local_options],ecx
        jc      .done
        mov     al,251
        jmp     .reply
.us_off:
        btr     [local_options],ecx
        jnc     .done
        mov     al,252
.reply:
        push    rax
        mov     al,255
        call    queue_byte
        pop     rax
        call    queue_byte
        mov     al,cl
        jmp     queue_byte
