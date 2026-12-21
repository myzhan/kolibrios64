; Native port of console_coff/examples/test_gets.asm.
define tool_file 'CONGET'
CONSOLE_EDIT_KEYS = 1
LINE_EDIT_UTF8 = 1
include '../common/coff-entry.inc'
include '../common/console-output.inc'
include '../common/line-edit.inc'
include '../common/line-insert.inc'
include '../common/utf8.inc'

virtual at tool_bss
line_buffer rb 256
input_len rd 1
cursor rd 1
first_col rd 1
select_all rb 1
paste_buffer rb 4
key_byte rb 1
echo_buffer rb 528
end virtual

tool_main:
.prompt:
        lea     rsi,[prompt]
        call    console_string
        xor     r12d,r12d             ; number of displayed scalars
        mov     [input_len],r12d
        mov     [cursor],r12d
        mov     [line_buffer],r12b
.next:
        call    get_byte
        cmp     al,3
        je      .done
        cmp     al,4
        je      .done
        cmp     al,10
        je      .enter
        cmp     al,13
        je      .enter
        cmp     al,27
        je      .clear
        ; Terminal's line mode sends Home, Left, End, Right and Delete
        ; as SOH, STX, ENQ, ACK and DEL respectively.
        mov     dl,0x47
        cmp     al,1
        je      .edit
        mov     dl,0x4b
        cmp     al,2
        je      .edit
        mov     dl,0x4f
        cmp     al,5
        je      .edit
        mov     dl,0x4d
        cmp     al,6
        je      .edit
        mov     dl,0x53
        cmp     al,127
        je      .edit
        xor     edx,edx
        cmp     al,128
        jae     .unicode
        cmp     al,8
        je      .edit
        cmp     al,32
        jb      .next
.edit:
        lea     rdi,[line_buffer]
        mov     r9d,255
        call    line_edit_key
        jmp     .update
.clear:
        mov     byte [line_buffer],0
        mov     dword [input_len],0
        mov     dword [cursor],0
        jmp     .update
.unicode:
        cmp     al,0xc2
        jb      .next
        cmp     al,0xf4
        ja      .next
        mov     r13d,2
        cmp     al,0xe0
        jb      .collect
        inc     r13d
        cmp     al,0xf0
        jb      .collect
        inc     r13d
.collect:
        lea     r14,[paste_buffer]
        mov     [r14],al
        mov     ebx,1
.more:
        call    get_byte
        mov     [r14+rbx],al
        inc     ebx
        cmp     ebx,r13d
        jb      .more
        mov     rsi,r14
        mov     ecx,r13d
        call    utf8_validate
        test    eax,eax
        jnz     .next
        lea     rdi,[line_buffer]
        mov     ecx,r13d
        mov     r9d,255
        call    line_insert_bytes
.update:
        call    redisplay
        cmp     dword [input_len],255
        jb      .next
        jmp     .echo
.enter:
        mov     eax,[input_len]
        mov     [cursor],eax
        call    redisplay
        lea     rsi,[newline]
        call    console_string
        cmp     dword [input_len],0
        je      .done
.echo:
        lea     rsi,[response]
        call    console_string
        lea     rsi,[line_buffer]
        call    console_string
        cmp     dword [input_len],255
        je      .prompt
        lea     rsi,[newline]
        call    console_string
        jmp     .prompt
.done:
        xor     eax,eax
        ret

get_byte:
        mov     edi,CONSOLE_READ
        lea     rsi,[key_byte]
        mov     edx,1
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        cmp     rax,1
        jne     .closed
        mov     al,[key_byte]
        ret
.closed:
        xor     edi,edi
        jmp     exit

; Terminal erases whole glyphs across soft wraps. Highlight the character
; at the insertion point without ever splitting its UTF-8 encoding.
redisplay:
        lea     rdi,[echo_buffer]
        mov     ecx,r12d
        mov     al,8
        rep stosb
        xor     r12d,r12d
        lea     rsi,[line_buffer]
        mov     edx,[cursor]
        add     rdx,rsi
.next:
        cmp     byte [rsi],0
        je      .write
        inc     r12d
        cmp     rsi,rdx
        jne     .ordinary
        mov     eax,0x6d375b1b
        stosd
        call    .scalar
        mov     eax,0x6d305b1b
        stosd
        jmp     .next
.ordinary:
        call    .scalar
        jmp     .next
.scalar:
        movsb
        mov     al,[rsi]
        and     al,0xc0
        cmp     al,0x80
        je      .scalar
        ret
.write:
        lea     rsi,[echo_buffer]
        mov     rdx,rdi
        sub     rdx,rsi
        jmp     console_bytes

prompt db 'Enter string (empty for exit): ',0
response db 'You entered: ',0
newline db 10,0
