/* Native wrappers occupy the preceding page. K64 applications have separate
 * executable and writable windows. Store initial data directly after code. */
ENTRY(dgen_main)
native_call = 0x100400100;
key_event = 0x100400110;
clock_ticks = 0x100400120;
load_bounded = 0x100400130;
sin = 0x100400140;
log = 0x100400150;
floor = 0x100400160;
pow = 0x100400170;
SECTIONS {
  . = 0x100401000;
  .text : {
    QUAD(dgen_main)
    QUAD(LOADADDR(.data))
    QUAD(SIZEOF(.data))
    *(.text*) *(.rodata*)
    . = ALIGN(64);
  }
  .data 0x100600000 : AT(ADDR(.text) + SIZEOF(.text)) {
    *(.data*) *(.got*)
  }
  .bss (NOLOAD) : { *(.bss*) *(COMMON) }
  ASSERT(. < 0x1007c0000, "DGen data exceeds writable window")
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.llvm_addrsig) }
}
memcpy = 0x100400180;
memset = 0x100400190;
memcmp = 0x1004001a0;
strlen = 0x1004001b0;
glyphs = 0x1004001c0;
