;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Input layer: private API, contract IRQ-v2 on top of IRQ-v1.
;;
;; Like the CPU, MM and IRQ modules this file repeats every frozen value
;; under the INPUT_ prefix instead of including a shared header. The core
;; contract file compares this copy with the shared K64_* spelling at
;; assembly time. The module is included after irq/irq.asm: it calls
;; vmm_map_mmio, irq_sti_wait, cpu_panic and the bounded console, reads
;; the public IRQ evidence labels (irq_test_ticks, irq_calib_hz) and
;; nothing else outside its own files.
;;
;; Calling convention (Microsoft x64, integer registers only):
;;  - integer arguments in RCX, RDX, R8, R9;
;;  - 32 bytes of shadow space, RSP mod 16 = 0 before a call, no red zone;
;;  - RBX, RBP, RSI, RDI and R12..R15 are callee saved;
;;  - EAX returns a signed status, RDX the primary result;
;;  - DF = 0 on return, IF unchanged by a returning call.
;;

INPUT_API_VERSION = 1

; ------------------------------------------------------------------
; status codes, EAX, signed, the shared foundation set
; ------------------------------------------------------------------

INPUT_OK            = 0
INPUT_EINVAL        = -1
INPUT_ENOMEM        = -2
INPUT_ENOENT        = -3
INPUT_EEXIST        = -4
INPUT_EPERM         = -5
INPUT_ENOTSUP       = -6
INPUT_ENOTREADY     = -7
INPUT_EALREADY      = -8
INPUT_EIO           = -9
INPUT_EOVERFLOW     = -10
INPUT_EFAULT        = -11
INPUT_EBUSY         = -12

; ------------------------------------------------------------------
; geometry and the private copies of the shared facts this layer reads
; ------------------------------------------------------------------

INPUT_PAGE_SIZE     = 0x1000
INPUT_DATA_ALIGN    = 0x1000

INPUT_PUTS_MAX      = 1024
INPUT_PUTHEX_DIGITS = 16

; ------------------------------------------------------------------
; the IOAPIC register window
;
; The IOAPIC lives at its architectural physical address, mapped through
; vmm_map_mmio at the frozen MMIO VA (PCD|RW|NX, one 4 KiB page). Access
; is indirect: IOREGSEL selects the register, IOWIN reads or writes it.
; ------------------------------------------------------------------

INPUT_IOAPIC_PA     = 0xFEC00000
INPUT_IOAPIC_VA     = 0xFFFFC00003000000

INPUT_IOAPIC_REGSEL = 0x00
INPUT_IOAPIC_WIN    = 0x10

INPUT_IOAPIC_IDX_VER    = 0x01
INPUT_DEVICE_KEYBOARD = 1
INPUT_DEVICE_POINTER  = 2
INPUT_VER_MIN       = 0x10
INPUT_RTE_MIN       = 13
INPUT_WAIT_SPIN     = 0x70000000
INPUT_TIMER_WINDOW  = 0x1000000

; ------------------------------------------------------------------
; keyboard and mouse decoding facts
; ------------------------------------------------------------------

INPUT_KBD_CAP       = 120               ; key buffer entries

; rax = queue sequence on entry, packed slot byte offset on return.
; Clobbers rcx and rdx. Producer and consumers run with IF clear.
macro input_kbd_slot
        xor     edx, edx
        mov     ecx, INPUT_KBD_CAP
        div     rcx
        mov     rax, rdx
        shl     rax, 4
end macro
INPUT_KBD_ENTRY     = 16                ; ascii qword + raw scancode qword
INPUT_SCANCODE_BREAK = 0x80
INPUT_RAW_E0_FLAG   = 0x100             ; extended keys store raw | 0x100
; USB Pause is one extended key per edge. Keep the 9-bit ABI and avoid
; feeding the display-only E1 sequence to the Ctrl or Num Lock handlers.
INPUT_SC_PAUSE      = INPUT_RAW_E0_FLAG or 0x45

if defined K64_RUNTIME
INPUT_MOUSE_EDGE_CAP = 32              ; power of two, keeps the newest edges
end if

; modifier bits of input_kbd_mods
INPUT_MOD_LSHIFT    = 0x01
INPUT_MOD_RSHIFT    = 0x02
INPUT_MOD_CTRL      = 0x04
INPUT_MOD_ALT       = 0x08
INPUT_MOD_CAPS      = 0x10
INPUT_MOD_NUM       = 0x20
INPUT_MOD_SCROLL    = 0x40

; set 1 make codes of the modifiers, breaks are make | 0x80
INPUT_SC_LSHIFT     = 0x2A
INPUT_SC_RSHIFT     = 0x36
INPUT_SC_CTRL       = 0x1D
INPUT_SC_ALT        = 0x38
INPUT_SC_CAPS       = 0x3A

INPUT_MOUSE_XMAX    = 1023
INPUT_MOUSE_YMAX    = 767
INPUT_MOUSE_XINIT   = 512
INPUT_MOUSE_YINIT   = 384
INPUT_ST_KBD_SCANCODE = 0x1E            ; 'a' make, break 0x9E
INPUT_ST_MOUSE_DX   = 5
INPUT_ST_MOUSE_DY   = -3
INPUT_STAGE_TIMER       = 5             ; no host action
INPUT_STAGE_DONE        = 6
INPUT_ST_KBD_FINAL   = 2
INPUT_ST_MOUSE_FINAL = 3
INPUT_IRQ_TICKS_BASE = 10               ; irq_selftest exit contract
INPUT_IRQ_TICKS_FINAL = INPUT_IRQ_TICKS_BASE + 1

; private copies of the IRQ LAPIC facts the timer leg uses
INPUT_LAPIC_VA        = 0xFFFFC00002000000
INPUT_LAPIC_LVT_TIMER = 0x320
INPUT_LAPIC_INIT_COUNT = 0x380
INPUT_LAPIC_DIVIDE    = 0x3E0
INPUT_LVT_MASK        = 0x10000
INPUT_LVT_ONESHOT     = 0x00000
INPUT_DIVIDE_16       = 0x3
INPUT_VEC_TIMER       = 0x20
INPUT_TICK_HZ         = 100

; self test leg numbers, the failure mask is a qword
INPUT_ST_BIT_IOAPIC     = 0
INPUT_ST_BIT_KBD_LIVE   = 3
INPUT_ST_BIT_MOUSE      = 4
INPUT_ST_BIT_TIMER      = 5
INPUT_ST_BIT_FINAL      = 6

; ------------------------------------------------------------------
; the static data region layout, offsets from input_data_start
; ------------------------------------------------------------------

INPUT_DATA_OFF_STATE         = 0
INPUT_DATA_OFF_TEST_MASK     = 8
INPUT_DATA_OFF_TEST_KBD      = 16
INPUT_DATA_OFF_TEST_MOUSE    = 24
INPUT_DATA_OFF_TEST_STAGE    = 32
INPUT_DATA_OFF_BUTTONS = 120
INPUT_DATA_OFF_MOUSE_BUTTONS = 48
INPUT_DATA_OFF_IOAPIC_VER    = 56
INPUT_DATA_OFF_IOAPIC_MAX    = 64
INPUT_DATA_OFF_KBD_MODS      = 80
INPUT_DATA_OFF_KBD_USED      = 96
INPUT_DATA_OFF_KBD_DROPS     = 104
INPUT_DATA_OFF_MOUSE_X       = 144
INPUT_DATA_OFF_MOUSE_Y       = 152
INPUT_DATA_OFF_KBD_BUF       = 168
INPUT_DATA_OFF_MESSAGES      = INPUT_DATA_OFF_KBD_BUF + INPUT_KBD_CAP * INPUT_KBD_ENTRY

; Unused offsets remain reserved for the smoke monitor ABI.
if INPUT_IOAPIC_PA <> 0xFEC00000 | INPUT_IOAPIC_VA <> 0xFFFFC00003000000
        err 'the IOAPIC addresses are frozen'
end if
if INPUT_IOAPIC_REGSEL <> 0x00 | INPUT_IOAPIC_WIN <> 0x10
        err 'IOREGSEL/IOWIN offsets'
end if
if INPUT_KBD_CAP <> 120 | INPUT_KBD_ENTRY <> 16
        err 'the key buffer is 120 entries of 16 bytes'
end if
if INPUT_MOUSE_XMAX <> 1023 | INPUT_MOUSE_YMAX <> 767
        err 'the coordinate clamp is the frozen 1024x768 geometry'
end if
if INPUT_ST_KBD_FINAL <> 2 | INPUT_ST_MOUSE_FINAL <> 3
        err 'the frozen final counts derive from the injection sequence'
end if
if INPUT_IRQ_TICKS_BASE <> 10 | INPUT_IRQ_TICKS_FINAL <> 11
        err 'the timer leg adds exactly one tick to the IRQ-v1 exit value'
end if
if INPUT_STAGE_DONE <> 6
        err 'the input smoke stage ends at 6'
end if
if INPUT_LAPIC_VA <> 0xFFFFC00002000000 | INPUT_LAPIC_LVT_TIMER <> 0x320
        err 'the private IRQ LAPIC copies drifted'
end if
if INPUT_LAPIC_INIT_COUNT <> 0x380 | INPUT_LAPIC_DIVIDE <> 0x3E0
        err 'the private IRQ timer count/divide copies drifted'
end if
if INPUT_LVT_MASK <> 0x10000 | INPUT_VEC_TIMER <> 0x20 | INPUT_TICK_HZ <> 100
        err 'the private IRQ mask/vector/tick copies drifted'
end if
if INPUT_DIVIDE_16 <> 0x3
        err 'divide by 16 must be encoded as 0x3'
end if
if INPUT_PUTS_MAX <> 1024 | INPUT_PUTHEX_DIGITS <> 16
        err 'the private console caps drifted'
end if

; ------------------------------------------------------------------
; register helper macros, the same full frame the IRQ module uses
; ------------------------------------------------------------------

macro input_enter
        push    rbp
        push    rbx
        push    rsi
        push    rdi
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp, 40
end macro

macro input_leave
        add     rsp, 40
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rdi
        pop     rsi
        pop     rbx
        pop     rbp
end macro
