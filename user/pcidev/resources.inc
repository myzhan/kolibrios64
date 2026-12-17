format_bdf:
        movzx   eax,word [r10+PCI_RECORD_BDF]
        call    format_routing_id
        jmp     two_spaces

format_routing_id:
        mov     edx,eax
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
        jmp     hex_digit

macro resource_text label
        lea     rsi,[label]
        mov     ecx,20
        call    copy_label
end macro

format_resource:
        call    format_bdf
        mov     al,[r10+PCI_RES_KIND]
        test    al,al
        jnz     .address
        mov     eax,[r10+PCI_RES_BASE]
        call    hex_word
        mov     al,':'
        stosb
        mov     ax,[r10+PCI_RES_BASE+2]
        call    hex_word
        resource_text cmd_label
        mov     ax,[r10+PCI_RES_BASE+4]
        call    hex_word
        test    byte [r10+PCI_RES_FLAGS],PCI_FUNC_GSI
        jz      .raw_irq
        resource_text int_label
        mov     al,[r10+PCI_RES_IRQ+1]
        add     al,'A'-1
        stosb
        resource_text gsi_label
        movzx   eax,word [r10+PCI_RES_GSI]
        call    format_capability.number
        test    byte [r10+PCI_RES_FLAGS],PCI_FUNC_INTX_ARMED
        jz      .parent
        test    byte [r10+PCI_RES_FLAGS],PCI_FUNC_INTX_SEEN
        jz      .armed
        resource_text int_seen
        jmp     .parent
.armed:
        resource_text int_armed
        jmp     .parent
.raw_irq:
        resource_text irq_label
        mov     al,[r10+PCI_RES_IRQ]
        call    hex_byte
        mov     al,'/'
        stosb
        mov     al,[r10+PCI_RES_IRQ+1]
        call    hex_byte
.parent:
        test    byte [r10+PCI_RES_FLAGS],PCI_FUNC_PARENT
        jz      .ari
        resource_text parent_label
        movzx   eax,word [r10+PCI_RES_PARENT]
        call    format_routing_id
.ari:
        test    byte [r10+PCI_RES_FLAGS],PCI_FUNC_ARI
        jz      .bridge
        resource_text ari_fn_label
        movzx   eax,byte [r10+PCI_RES_BDF]
        call    format_capability.number
.bridge:
        cmp     byte [r10+PCI_RES_HEADER],1
        jne     .end
        resource_text bus_label
        mov     al,[r10+PCI_RES_LIMIT]
        call    hex_byte
        mov     al,'>'
        stosb
        mov     al,[r10+PCI_RES_LIMIT+1]
        call    hex_byte
        mov     al,'-'
        stosb
        mov     al,[r10+PCI_RES_LIMIT+2]
        call    hex_byte
        jmp     .end
.address:
        cmp     al,PCI_RES_EXT
        je      format_extended
        cmp     al,PCI_RES_CAP
        je      format_capability
        cmp     al,PCI_RES_ROM
        je      .rom
        ja      .window
        resource_text bar_label
        mov     al,[r10+PCI_RES_KIND]
        add     al,'0'-PCI_RES_BAR0
        stosb
        call    space
        jmp     .type
.rom:
        resource_text rom_label
        jmp     .base
.window:
        resource_text window_label
.type:
        test    byte [r10+PCI_RES_FLAGS],2
        jz      .mmio
        resource_text io_label
        jmp     .base
.mmio:
        resource_text mem_label
        test    byte [r10+PCI_RES_FLAGS],8
        jz      .narrow
        mov     ax,'64'
        jmp     .width
.narrow:
        mov     ax,'32'
.width:
        stosw
        test    byte [r10+PCI_RES_FLAGS],4
        jz      .base
        resource_text pref_label
.base:
        call    space
        mov     rax,[r10+PCI_RES_BASE]
        call    resource_hex64
        cmp     byte [r10+PCI_RES_KIND],PCI_RES_WINDOW
        jne     .state
        mov     al,'-'
        stosb
        mov     rax,[r10+PCI_RES_LIMIT]
        call    resource_hex64
.state:
        test    byte [r10+PCI_RES_FLAGS],1
        jnz     .end
        resource_text off_label
.end:
        mov     byte [rdi],0
        ret

resource_hex64:
        push    rax
        shr     rax,32
        call    .dword
        pop     rax
.dword:
        push    rax
        shr     eax,16
        call    hex_word
        pop     rax
        jmp     hex_word

parent_label db ' via ',0
ari_fn_label db '  ARI fn ',0
cmd_label db '  CMD ',0
int_seen db ' seen',0
int_armed db ' armed',0
int_label db '  INT',0
gsi_label db ' GSI ',0
irq_label db '  IRQ/pin ',0
bus_label db '  buses ',0
bar_label db 'BAR',0
rom_label db 'ROM',0
window_label db 'Window ',0
io_label db 'IO',0
mem_label db 'MMIO',0
pref_label db ' pref',0
off_label db ' disabled',0

include 'capabilities.inc'
include 'extended.inc'
