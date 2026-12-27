; Keep the Shell / classic CMD dispatch ABI. kfetch-art.inc's second
; column contains C formatting callbacks for the six dynamic rows.
assert SYSTEM_POWER = 43 & POWER_OFF = 2 & POWER_RESTART = 3
assert SYSTEM_KERNEL_VERSION = 173 & KERNEL_VERSION_SIZE = 16 & SYSTEM_NATIVE_ABI = 103
assert SYSTEM_GRAPHICS_INFO = 175 & GRAPHICS_OUTPUT = 1
assert SYSTEM_DISPLAY_MODE = 94 & DISPLAY_QUERY = 0

cmd_about:
        call_shell_c shell_about
        ret
cmd_ver:
        mov     rdi,rsi
        call_shell_c shell_ver
        ret
cmd_shutdown:
        mov     rdi,rsi
        call_shell_c shell_shutdown
        ret
cmd_reboot:
        mov     rdi,rsi
        call_shell_c shell_reboot
        ret
cmd_kfetch:
        mov     rdi,rsi
        call_shell_c shell_kfetch
        ret

; CPUID leaf zero returns exactly 12 vendor bytes in EBX, EDX, ECX.
shell_cpuid_vendor:
        push    rbx
        xor     eax,eax
        cpuid
        mov     [rdi],ebx
        mov     [rdi+4],edx
        mov     [rdi+8],ecx
        pop     rbx
        ret

include 'kfetch-art.inc'
assert fetch_rows.end - fetch_rows = 21 * 16
