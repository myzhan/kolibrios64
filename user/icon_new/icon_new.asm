; programs/system/icon_new/icon.asm: the desktop handles redraw, drag and
; menus. One hidden @ICON accepts the original IPCCreateIcon messages.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/system.inc'
include '../common/screen.inc'
include '../common/process.inc'
include '../common/events.inc'
ICONS_USE_WIDE = 1
include '../common/desktop-icons.inc'

virtual at 0x100600000
queue: rb IPC_MAX_BYTES
batch rb IPC_MAX_BYTES
candidate rb ICON_BYTES
icons: rb ICONS_BYTES
end virtual

start:
        cld
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        ; Theme installers wait for this explicit, one-shot import.
        mov     eax,[r12]
        or      eax,202020h
        cmp     eax,'ini'
        je      import_once
        mov     edi,PROCESS_IPC_JOIN
        lea     rsi,[queue]
        mov     edx,IPC_MAX_BYTES
        xor     r10d,r10d
        mov     eax,10
        syscall
        test    rax,rax
        jnz     exit_status            ; the first receiver owns the queue

        ; A stock AUTORUN.DAT can invoke @ICON on every boot. Preserve a
        ; saved grid and stay available even on a desktop without ICON.INI.
        lea     rdi,[layout]
        xor     esi,esi
        mov     eax,4
        syscall
        cmp     rax,-3
        je      .import
        test    rax,rax
        js      exit_status
        mov     rdi,rax
        mov     eax,6
        syscall
        jmp     wait_ipc
.import:
        call    reload
wait_ipc:
        mov     edi,EVENT_IPC
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      exit_status
        test    eax,EVENT_IPC
        jz      wait_ipc
        ; Release the receive area before parsing, saving or redrawing.
        mov     eax,1
        xchg    eax,[queue+IPC_LOCK]
        test    eax,eax
        jnz     wait_ipc
        mov     ecx,[queue+IPC_USED]
        sub     ecx,IPC_HEADER
        cmp     ecx,IPC_MAX_BYTES-IPC_HEADER
        ja      .reset
        lea     rsi,[queue+IPC_HEADER]
        lea     rdi,[batch]
        mov     r12,rdi
        rep movsb
        mov     r13,rdi
        mov     dword [queue+IPC_USED],IPC_HEADER
        mov     dword [queue+IPC_LOCK],0
.next:
        lea     rsi,[r12+IPC_DATA]
        cmp     rsi,r13
        ja      wait_ipc
        mov     rcx,r13
        sub     rcx,rsi
        mov     rax,[r12+IPC_LENGTH]
        cmp     rax,rcx
        ja      wait_ipc
        lea     r12,[rsi+rax]
        cmp     eax,15                 ; x,y, digit, label, path, four NULs
        jb      .next
        call    create_icon
        jmp     .next
.reset:
        mov     dword [queue+IPC_USED],IPC_HEADER
        mov     dword [queue+IPC_LOCK],0
        jmp     wait_ipc

import_once:
        call    reload
exit_status:
        xor     edi,edi
        test    rax,rax
        sets    dil
        xor     eax,eax
        syscall
        ud2
reload:
        mov     esi,ICONS_RELOAD_INI
request:
        mov     edi,SYSTEM_DESKTOP_ICONS
        lea     rdx,[icons]
        mov     eax,SYS_SYSTEM
        syscall
        ret
parent db '/SETTINGS',0
layout db '/SETTINGS/ICONS64.CFG',0

; RSI..R12 = signed dword X,Y, then four ASCIIZ fields in upstream order.
; Keep R12/R13 across a packet, even one rejected before the last field.
create_icon:
        mov     rbp,rsi
        lea     r15,[candidate]
        mov     rdi,r15
        xor     eax,eax
        mov     ecx,ICON_BYTES/8
        rep stosq
        lea     rsi,[rbp+8]
        xor     edx,edx
.digit:
        cmp     rsi,r12
        jae     .done
        lodsb
        test    al,al
        jz      .number
        sub     al,'0'
        cmp     al,9
        ja      .done
        movzx   eax,al
        imul    edx,10
        add     edx,eax
        cmp     edx,ICON_COUNT
        jae     .done
        jmp     .digit
.number:
        lea     rax,[rbp+9]
        cmp     rsi,rax
        je      .done
        mov     [r15+ICON_IMAGE],edx
        lea     rdi,[r15+ICON_LABEL]
        mov     ecx,ICON_LABEL_MAX+1
        call    field
        jc      .done
        cmp     byte [r15+ICON_LABEL],0
        je      .done
        lea     rdi,[r15+ICON_PATH]
        mov     ecx,ICON_TEXT_BYTES
        lea     rax,[rsi+2]
        cmp     rax,r12               ; nonempty path and at least one NUL
        jae     .done
        cmp     byte [rsi],0
        je      .done
        cmp     byte [rsi],'/'
        je      .absolute
        cmp     word [rsi+1],':/'
        je      .absolute
        mov     dword [rdi],'/SYS'
        mov     byte [rdi+4],'/'
        add     rdi,5
        sub     ecx,5
.absolute:
        call    field
        jc      .done
        lea     rdi,[r15+ICON_ARGUMENT]
        mov     ecx,ICON_TEXT_BYTES
        call    field
        jc      .done
        cmp     rsi,r12
        jne     .done

        mov     edi,SYSTEM_SCREEN_WORKAREA
        mov     eax,SYS_SYSTEM
        syscall
        mov     r14d,edx
        movzx   ecx,ax
        inc     ecx
        shr     eax,16
        mov     edx,eax
        sub     ecx,edx
        mov     eax,[rbp]
        mov     ebx,68
        call    coordinate
        jc      .done
        mov     [r15+ICON_X],eax
        mov     [r15+ICON_DX],dl
        movzx   ecx,r14w
        shr     r14d,16
        inc     ecx
        sub     ecx,r14d
        mov     eax,ecx
        xor     edx,edx
        mov     edi,6
        div     edi                   ; desktop's six minimum shortcut rows
        cmp     ebx,eax
        cmova   ebx,eax
        mov     edx,r14d
        mov     eax,[rbp+4]
        call    coordinate
        jc      .done
        mov     [r15+ICON_Y],eax
        mov     [r15+ICON_DY],dl
        cmp     word [r15+ICON_DX],0
        je      .commit
        mov     word [r15+ICON_OFFSET_TAG],'PX'
.commit:
        ; The kernel validates coordinates, duplicate cells and program
        ; paths, and refuses a stale snapshot if another editor won.
        mov     esi,ICONS_WIDE_SNAPSHOT
        call    request
        test    rax,rax
        jnz     .done
        mov     eax,[icons+ICONS_COUNT]
        cmp     eax,ICONS_MAX
        jae     .done
        imul    eax,ICON_BYTES
        lea     rdi,[icons+ICONS_ITEMS]
        add     rdi,rax
        mov     rsi,r15
        mov     ecx,ICON_BYTES/8
        rep movsq
        inc     dword [icons+ICONS_COUNT]
        mov     rbp,r8
        call    .save
        cmp     rax,-3
        jne     .done
        ; On an original volume /SETTINGS may not yet exist. Retry with
        ; the same revision to avoid overwriting a concurrent grid edit.
        mov     edi,1                  ; MUT_MKDIR
        lea     rsi,[parent]
        mov     eax,11
        syscall
.save:
        mov     r10,rbp
        mov     esi,ICONS_WIDE_SAVE_CHECKED
        jmp     request
.done:
        ret

; Copy one complete field including the terminator. Never read the next
; IPC record to find a missing terminator.
field:
        cmp     rsi,r12
        jae     .bad
        lodsb
        stosb
        test    al,al
        jz      .ok
        loop    field
.bad:
        stc
        ret
.ok:
        clc
        ret

; EAX screen pixel (negative relative to last usable pixel), EDX origin,
; ECX extent, EBX cell pitch. Return nearest signed cell and pixel offset.
coordinate:
        test    ebx,ebx
        jz      .bad
        cmp     ecx,ebx
        jb      .bad
        test    eax,eax
        js      .negative
        sub     eax,edx
        jmp     .bounds
.negative:
        lea     eax,[rax+rcx-1]
.bounds:
        mov     edx,ecx
        sub     edx,ebx
        cmp     eax,edx
        ja      .bad
        mov     edx,ecx
        shr     edx,1
        cmp     eax,edx
        jbe     .round
        sub     eax,ecx
.round:
        mov     esi,eax
        cdq
        xor     eax,edx
        sub     eax,edx
        mov     ecx,ebx
        shr     ecx,1
        add     eax,ecx
        xor     edx,edx
        div     ebx
        test    esi,esi
        jns     .offset
        neg     eax
.offset:
        mov     edx,ebx
        imul    edx,eax
        sub     esi,edx
        mov     edx,esi
        clc
        ret
.bad:
        stc
        ret
