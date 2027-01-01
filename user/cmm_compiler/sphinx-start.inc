; The C++ cross compiler is a KTCC-linked program. Keep its syscall adapters
; at their ABI offsets, while retaining the console tool's 16 MiB stack.
namespace sphinx
    virtual at APP_BASE
        include '../ktcc/startup.inc'
        load adapters:120 from APP_BASE + 104
    end virtual
    assert $ <= APP_BASE + 104
    db APP_BASE + 104 - $ dup 0
    db adapters
    include 'sphinx.inc'
    assert $ = APP_BASE + kt_source + kt_count
end namespace
include 'target.inc'

sphinx_main:
    lea rsi,[APP_BASE+sphinx.kt_source]
    mov rdi,0x100600000
    mov ecx,sphinx.kt_count
    rep movsb
    mov rdi,r12
    jmp sphinx.kt_entry
