; Single-screen hardware inventory. --audio also initializes the selected
; PCM backend without sending samples or acquiring a stream.
; The common console entry opens TERM when launched directly from AUTORUN.
define tool_file 'HWPROBE'
include '../common/coff-entry.inc'
include '../common/console-output.inc'
include '../common/display-mode.inc'
include '../common/pci.inc'
include '../common/hardware-format.inc'
include '../common/decimal.inc'

; TERM has 17 rows. Leave room for its exit line and the final newline.
; Store one device per class first, then fill spare slots with duplicates.
MAX_DEVICES = 16
ROLE_SIZE = 16
roles:
        ; Match class/subclass/programming interface after removing revision.
        dd 030000h,0ff0000h
        db 'GPU     '
        dd 060100h,0ffff00h
        db 'LPC/ISA '
        dd 020000h,0ffff00h
        db 'Ethernet'
        dd 028000h,0ffff00h
        db 'WLAN?   '                  ; other network, often Wi-Fi
        dd 0d0000h,0ff0000h
        db 'Wireless'
        dd 0c0330h,0ffffffh
        db 'xHCI    '
        dd 0c0300h,0ffff00h
        db 'USB     '
        dd 040300h,0ffff00h
        db 'HD Audio'
        dd 040100h,0ffff00h
        db 'Audio   '
        dd 010600h,0ffff00h
        db 'SATA    '
        dd 010802h,0ffffffh
        db 'NVMe    '
        dd 010000h,0ff0000h
        db 'Storage '
        dd 080500h,0ffff00h
        db 'SD host '
        dd 0c0500h,0ffff00h
        db 'SMBus   '
        dd 060000h,0ffff00h
        db 'Host    '
roles_end:
assert (roles_end-roles) mod ROLE_SIZE = 0
assert roles_end-roles <= MAX_DEVICES*ROLE_SIZE
assert PCI_RECORD_SIZE = ROLE_SIZE

virtual at tool_bss
report  rb 1280
brand   rb 49
audio_request rb 1
dp_present rb 1
align 8
record  rb PCI_RECORD_SIZE
first   rb roles_end-roles
extra   rb MAX_DEVICES*PCI_RECORD_SIZE
slots_end:
end virtual

macro query op*
        push    rdi
        mov     edi,op
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdi
end macro

macro append item*
        lea     rsi,[item]
        mov     ecx,CONSOLE_TEXT_COLUMNS
        call    copy_label
end macro

tool_main:
        test    rdi,rdi
        jz      .start
        cmp     dword [rdi],'--au'
        jne     .start
        cmp     dword [rdi+4],'dio'
        sete    byte [audio_request]
.start:
        lea     rdi,[report]
        call    cpu_info
        call    graphics
        call    usb_hosts
        call    audio_info
        call    pci_devices
        lea     rsi,[report]
        mov     rdx,rdi
        sub     rdx,rsi
        call    console_bytes
        xor     eax,eax
        ret

number:
        call    format_decimal
        dec     rdi
        ret

newline:
        mov     al,10
        stosb
        ret

cpu_info:
        append  title
        query   SYSTEM_CPU_ONLINE
        mov     ebx,edx
        call    number
        mov     al,'/'
        stosb
        mov     eax,ebx
        call    number
        append  online
        ; Preserve the CPU model and fit the total on the same TERM row.
        query   SYSTEM_HIGH_MEMORY
        test    rax,rax
        jle     .brand
        query   SYSTEM_MEMORY
        shr     rax,20
        call    number
        append  ram_mib
.brand:

        ; Read only the vendor or brand leaves, never the serial number.
        mov     eax,80000000h
        cpuid
        lea     r8,[brand]
        cmp     eax,80000004h
        jb      .vendor
        mov     r9d,80000002h
.part:
        mov     eax,r9d
        cpuid
        mov     [r8],eax
        mov     [r8+4],ebx
        mov     [r8+8],ecx
        mov     [r8+12],edx
        add     r8,16
        inc     r9d
        cmp     r9d,80000004h
        jbe     .part
        jmp     .trim
.vendor:
        xor     eax,eax
        cpuid
        mov     [r8],ebx
        mov     [r8+4],edx
        mov     [r8+8],ecx
.trim:
        lea     rsi,[brand]
.skip:
        lodsb
        cmp     al,' '
        je      .skip
        lea     rcx,[report+CONSOLE_TEXT_COLUMNS-1]
        sub     rcx,rdi
        mov     eax,44
        cmp     ecx,eax
        cmova   ecx,eax
        mov     al,[rsi-1]
.copy:
        cmp     al,32
        jb      .done
        cmp     al,126
        ja      .done
        stosb
        lodsb
        loop    .copy
.done:
        jmp     newline

graphics:
        append  output
        mov     esi,DISPLAY_QUERY
        query   SYSTEM_DISPLAY_MODE
        mov     r14d,edx
        xor     r15d,r15d              ; no DP result for the desktop row
        mov     esi,GRAPHICS_OUTPUT
        call    dimensions
        cmp     r14b,DISPLAY_GOP
        je      .gop
        cmp     r14b,DISPLAY_VIRTIO
        jne     .desktop
        append  virtio
        jmp     .desktop
.gop:
        append  gop
        test    r14d,DISPLAY_INTEL_DP
        jz      .desktop
        mov     esi,DISPLAY_DP_LINK
        query   SYSTEM_DISPLAY_MODE
        test    rax,rax
        js      .desktop
        movzx   ebx,dl
        cmp     ebx,1
        jb      .desktop
        cmp     ebx,3
        ja      .desktop
        mov     byte [dp_present],1
        ; Keep the same snapshot across the two existing rows. R15D
        ; holds a valid bit, the lane count and the current DP flags.
        mov     r14d,r8d
        mov     r15d,edx
        and     r15d,0ff00h
        or      r15d,10000h
        and     r9d,127
        or      r15d,r9d
        xor     edx,edx
        mov     ecx,1000
        div     ecx
        mov     ebp,edx
        push    rax
        append  dp_port
        lea     eax,[rbx+'A']
        stosb
        call    space
        pop     rax
        call    number
        ; Always print three fractional digits, including leading zeros.
        lea     eax,[rbp+1000]
        call    number
        mov     byte [rdi-4],'.'
        append  hertz
.desktop:
        call    newline
        append  desktop
        mov     esi,GRAPHICS_DESKTOP
        call    dimensions
        test    r15d,r15d
        jz      newline
        call    two_spaces
        mov     eax,r14d
        xor     edx,edx
        mov     ecx,1000
        div     ecx
        call    number
        append  dp_clock
        mov     eax,r15d
        shr     eax,8
        movzx   eax,al
        call    number
        mov     eax,r15d
        and     eax,38h
        jz      .status
        cmp     eax,8
        je      .disconnected
        cmp     eax,30h
        je      .failed
        append  dp_training
        jmp     newline
.disconnected:
        append  dp_off
        jmp     newline
.failed:
        append  dp_failed
        jmp     newline
.status:
        test    r15b,1
        jz      .no_dpcd
        test    r15b,2
        jz      .mismatch
        test    r15b,4
        jz      .unlocked
        test    r15b,40h
        jz      .ok
        append  dp_restored
.hint:
        cmp     byte [audio_request],0
        je      newline
        append  dp_keys
        jmp     newline
.ok:
        append  dp_ok
        jmp     .hint
.no_dpcd:
        append  dp_unread
        jmp     newline
.mismatch:
        append  dp_mismatch
        jmp     newline
.unlocked:
        append  dp_unlocked
        jmp     newline

dimensions:
        query   SYSTEM_GRAPHICS_INFO
        test    rax,rax
        js      .unknown
        movzx   ebx,ax
        mov     ebp,edx
        mov     r12,r8
        mov     r13d,r9d
        shr     eax,16
        call    number
        mov     al,'x'
        stosb
        mov     eax,ebx
        call    number
        call    two_spaces
        mov     eax,ebp
        call    number
        append  bpp
        cmp     r13d,GRAPHICS_BGRX
        je      .bgrx
        append  rgbx
        jmp     .stride
.bgrx:
        append  bgrx
.stride:
        append  stride
        mov     rax,r12
        call    number
        append  bytes_label
        ret
.unknown:
        append  unavailable
        ret

; Input EDX = vendor | device << 16.
pci_id:
        mov     eax,edx
        call    hex_word
        mov     al,':'
        stosb
        mov     eax,edx
        shr     eax,16
        jmp     hex_word

usb_hosts:
        xor     ebp,ebp
        xor     ebx,ebx
.next:
        mov     esi,ebp
        query   SYSTEM_USB_HOST_STATUS
        test    rax,rax
        js      .advance
        mov     r12,rax
        mov     r14,rax
        shr     r14,48
        and     r14d,3
        inc     ebx
        append  xhci
        mov     eax,ebp
        call    hex_digit
        call    space
        call    pci_id
        lea     r13,[usb_labels]
.field:
        mov     rsi,r13
        mov     ecx,16
        call    copy_label
        mov     r13,rsi
        mov     eax,r12d
        call    hex_byte
        shr     r12,8
        cmp     byte [r13],0
        jne     .field
        ; Decode the HID mask for a quick keyboard/pointer check.
        call    space
        lea     rsi,[input_labels]
        mov     eax,[rsi+r14*4]
        stosd
        call    newline
.advance:
        inc     ebp
        cmp     ebp,2
        jb      .next
        test    ebx,ebx
        jnz     .done
        append  no_xhci
        call    newline
.done:
        ret

audio_info:
        cmp     byte [audio_request],0
        je      .out
        query   SYSTEM_PCM_PENDING
        mov     rbp,rax
        query   SYSTEM_HDA_INFO
        test    rax,rax
        js      .other
        mov     ebx,edx
        mov     r14d,r8d
        mov     edx,eax
        rol     edx,16
        append  hda_name
        call    pci_id
        append  hda_addr
        mov     eax,r14d
        call    hex_digit
        lea     r13,[pin_labels]
.field:
        mov     rsi,r13
        mov     ecx,16
        call    copy_label
        mov     r13,rsi
        mov     eax,ebx
        call    hex_byte
        shr     ebx,8
        cmp     byte [r13],0
        jne     .field
.dp:
        ; Autorun can precede the first DP poll. Give the desktop up to
        ; 25 sleeps of 50 ms to scan EDID and enable the stream. Never
        ; request a route or delay when the user has switched it off.
        mov     ebp,25
.poll:
        mov     esi,4
        query   SYSTEM_HDA_DP
        cmp     byte [dp_present],0
        jne     .detail
        ; The display query can lose the live pipe before this row.
        ; Only show a cached diagnosis, never infer DP from plain GOP.
        test    rax,rax
        js      newline
        test    eax,0xf800
        jz      newline
.detail:
        test    rax,rax
        jns     .snapshot
        mov     esi,3
        query   SYSTEM_HDA_DP
        test    rax,rax
        js      .legacy
.snapshot:
        mov     ebx,eax
        cmp     al,3
        jae     .state
        test    al,al
        jnz     .pending
        test    ah,1
        jz      .state
.pending:
        test    ebp,ebp
        jz      .state
        dec     ebp
        push    rdi
        mov     esi,5
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        pop     rdi
        jmp     .poll
.legacy:
        xor     esi,esi
        query   SYSTEM_HDA_DP
        mov     ebx,3                   ; no diagnostic fields
.state:
        movzx   eax,al
        cmp     rax,5
        ja      newline
        lea     rsi,[dp_states]
        shl     eax,4
        add     rsi,rax
        ; Replace the state only for a known reason. Keep the line
        ; within TERM's 74 columns, including AHL and the codec mask.
        mov     eax,ebx
        shr     eax,11
        and     eax,31
        dec     eax
        cmp     eax,(dp_reasons_end-dp_reasons)/16
        jae     .label
        shl     eax,4
        lea     rsi,[dp_reasons]
        add     rsi,rax
.label:
        mov     ecx,16
        call    copy_label
        cmp     bl,3
        je      newline
        ; AHL = autostart pending, HPD observed, link armed. Lowercase
        ; means absent. Leave room for all 15 codec addresses in hex.
        call    space
        iterate flag,'A','H','L'
                mov     al,flag
                test    bh,1
                jnz     @f
                or      al,0x20
@@:             stosb
                shr     bh,1
        end iterate
        mov     al,':'
        stosb
        mov     eax,ebx
        shr     eax,16
        call    hex_word
        jmp     newline
.other:
        test    rbp,rbp
        js      .error
        append  other_pcm
        jmp     .dp
.error:
        append  pcm_error
        mov     rax,rbp
        neg     rax
        call    number
        jmp     .dp
.out:
        ret

pci_devices:
        xor     edx,edx
        xor     r12d,r12d
        lea     r13,[extra]
.scan:
        lea     rsi,[record]
        query   SYSTEM_PCI_NEXT
        test    rax,rax
        js      .error
        jz      .show
        mov     edx,eax
        mov     eax,dword [record+PCI_RECORD_CLASS]
        shr     eax,8
        xor     ebx,ebx
        lea     r8,[roles]
.classify:
        mov     ecx,eax
        and     ecx,[r8+rbx+4]
        cmp     ecx,[r8+rbx]
        je      .found
        add     ebx,ROLE_SIZE
        cmp     ebx,roles_end-roles
        jb      .classify
        jmp     .scan
.found:
        inc     r12d
        lea     r9,[first]
        add     r9,rbx
        cmp     dword [r9+12],0
        je      .store
        lea     r9,[slots_end]
        cmp     r13,r9
        jae     .scan
        mov     r9,r13
        add     r13,PCI_RECORD_SIZE
.store:
        ; The saved row replaces the unused IRQ field with a label RVA.
        mov     rax,qword [record]
        mov     [r9],rax
        mov     eax,dword [record+PCI_RECORD_CLASS]
        mov     [r9+8],eax
        add     ebx,roles+8-APP_BASE
        mov     [r9+12],ebx
        jmp     .scan
.show:
        append  columns
        call    newline
        lea     r13,[first]
        lea     r14,[slots_end]
        xor     ebp,ebp
.row:
        cmp     dword [r13+12],0
        je      .next
        call    pci_row
        inc     ebp
        test    ebp,1
        jz      .end_row
        ; Keep both BDFs clear of the boot cursor at screen center.
        mov     rax,2020202020202020h
        stosq
        jmp     .next
.end_row:
        call    newline
        cmp     ebp,MAX_DEVICES
        je      .summary
.next:
        add     r13,PCI_RECORD_SIZE
        cmp     r13,r14
        jb      .row
        test    ebp,1
        jz      .summary
        call    newline
.summary:
        test    r12d,r12d
        jz      .none
        sub     r12d,ebp
        jz      .done
        ; Reserve the last two rows for the program exit and cursor.
        cmp     byte [audio_request],0
        jne     .done
        mov     eax,r12d
        call    number
        append  omitted
        jmp     newline
.none:
        append  no_devices
        jmp     newline
.error:
        append  pci_error
        jmp     newline
.done:
        ret

; 33 columns per PCI function. BDF, vendor/device and class are hexadecimal.
pci_row:
        movzx   edx,word [r13+PCI_RECORD_BDF]
        mov     eax,edx
        shr     eax,8
        call    hex_byte
        mov     al,':'
        stosb
        mov     eax,edx
        shr     eax,3
        and     eax,31
        call    hex_byte
        mov     al,'.'
        stosb
        mov     eax,edx
        and     eax,7
        call    hex_digit
        call    space
        mov     edx,[r13+PCI_RECORD_ID]
        call    pci_id
        call    space
        movzx   eax,word [r13+PCI_RECORD_CLASS+2]
        call    hex_word
        movzx   eax,byte [r13+PCI_RECORD_CLASS+1]
        call    hex_byte
        call    space
        mov     esi,[r13+12]
        mov     rax,APP_BASE
        add     rsi,rax
        cmp     word [r13+PCI_RECORD_ID],8086h
        jne     .label
        cmp     word [r13+PCI_RECORD_CLASS+2],0601h
        jne     .label
        lea     rsi,[intel_lpc]
.label:
        mov     ecx,8
        rep     movsb
        ret

title       db 'HWPROBE  CPU ',0
online      db ' online  ',0
ram_mib     db ' MiB  ',0
output      db 'Output   ',0
desktop     db 'Desktop  ',0
gop         db '  GOP',0
dp_port     db '  DP-',0
hertz       db 'Hz',0
dp_clock    db 'MHz x',0
dp_keys     db ' VMODE F8',0
dp_states:
iterate state,'OFF','WAIT','SYNC','48k stereo','NO PCM','NO HDA'
        db ' DP ',state,0
        db %*16-($-dp_states) dup 0
end iterate
dp_reasons:
iterate reason,'PATH','POWER','MMIO','TRAIN','HPD','DPCD','CONFIG','LANES','CHANGE','EDID','EDID!','STALL','NO CAD','ID','D0','ROUTE','CLOCK','PIN','VERIFY','WAKE','VERB'
        db ' DP ',reason,0
        db %*16-($-dp_reasons) dup 0
end iterate
dp_reasons_end:
hda_name    db 'HDA codec ',0
hda_addr    db ' CAD=',0
pin_labels  db ' OUT=',0,' HP=',0,' LINE=',0,' AUTO=',0,0
other_pcm   db 'PCM selected a non-HDA device',0
pcm_error   db 'PCM unavailable, status -',0
dp_ok       db ' OK',0
dp_training db ' CHECKING',0
dp_off      db ' OFFLINE',0
dp_failed   db ' FAILED',0
dp_restored db ' RESTORED',0
dp_unread   db ' NO DPCD',0
dp_mismatch db ' MISMATCH',0
dp_unlocked db ' UNLOCKED',0
virtio      db '  VirtIO',0
bpp         db 'bpp ',0
bgrx        db 'BGRX',0
rgbx        db 'RGBX',0
stride      db '  pitch ',0
bytes_label db ' B',0
unavailable db 'unavailable',0
xhci        db 'xHCI',0
usb_labels  db ' stage=',0,' on=',0,' ports=',0,' pwr=',0,' conn=',0,' OC=',0,' HID=',0,0
input_labels db 'K-M-','K+M-','K-M+','K+M+'
no_xhci     db 'xHCI status unavailable',0
columns     db 'PCI BDF VID:DID   Class  Type            PCI BDF VID:DID   Class  Type',0
intel_lpc   db 'PCH/LPC '
omitted     db ' more devices (see PCIDEV)',0
no_devices  db 'No matching PCI functions',0
pci_error   db 'PCI scan unavailable',0
