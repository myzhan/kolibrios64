; Original by Marat Zakiyanov (Mario79), v0.2.
; Port of programs/system/hdd_info/hdd_info.asm show_InfoBlock and
; show_SmartBlock. Both live IDENTIFY and .NFO keep the original swapped
; words. Read numerics through id_word without modifying the saved image.
INFO_ROWS = 10
FIELD_BYTES = 80
details_tab db 'Details',0
commands_tab db 'Commands',0
previous_label db '<',0
next_label db '>',0
name_label db 'Name',0
details_heading db 'IDENTIFY field',0
value_heading db 'Value',0
feature_heading db 'Command set / feature',0
support_heading db 'Supported',0
enabled_heading db 'Enabled',0
parallel db 'Parallel',0
serial_ata db 'Serial',0
ssd db 'Solid state',0
smart_unknown db '?',0

; Use the compact original 6x9 font for the long descriptions. RSI
; receives a string, EDI is the left edge, R14D the row top.
info_label:
        imul    eax,r14d,STRIDE
        lea     r8,[frame+4*STRIDE]
        add     r8,rax
        lea     r8,[r8+rdi*4]
        push    rbx
        mov     ebx,INK
        call    draw_text6
        pop     rbx
        ret

draw_smart_name:
        lea     rsi,[smart_names]
.search:
        lodsb
        cmp     al,r15b
        je      .found
        test    al,al
        jz      .unknown
.skip:
        lodsb
        test    al,al
        jnz     .skip
        jmp     .search
.unknown:
        lea     rsi,[smart_unknown]
.found:
        mov     edi,312
        jmp     info_label

draw_info_pages:
        cmp     byte [have_id],0
        je      draw_identify
        mov     r14d,86
        mov     r13d,INFO_ROWS
        cmp     dword [page],4
        je      .features
        canvas_text 16,67,MUTED,details_heading
        canvas_text 440,67,MUTED,value_heading
        mov     eax,DETAIL_PAGES
        call    draw_page_number
        imul    eax,[info_page],INFO_ROWS*FIELD_BYTES
        lea     r12,[details]
        add     r12,rax
.detail:
        lea     rsi,[r12+16]
        mov     edi,16
        call    info_label
        movzx   ecx,byte [r12]
        call    id_word
        lea     rdi,[number]
        call    qword [r12+8]
        mov     edi,440
        mov     esi,r14d
        mov     edx,INK
        call    draw_text
        add     r12,FIELD_BYTES
        add     r14d,18
        dec     r13d
        jnz     .detail
        ret

.features:
        canvas_text 16,67,MUTED,feature_heading
        canvas_text 440,67,MUTED,support_heading
        canvas_text 540,67,MUTED,enabled_heading
        mov     eax,COMMAND_PAGES
        call    draw_page_number
        imul    eax,[info_page],INFO_ROWS*FIELD_BYTES
        lea     r12,[commands]
        add     r12,rax
.next:
        lea     rax,[commands_end]
        cmp     r12,rax
        jae     .done
        lea     rsi,[r12+16]
        mov     edi,16
        call    info_label
        movzx   ecx,byte [r12]
        mov     edi,440
        call    draw_feature
        movzx   ecx,byte [r12+1]
        mov     edi,540
        call    draw_feature
        add     r12,FIELD_BYTES
        add     r14d,18
        dec     r13d
        jnz     .next
.done:
        ret

draw_page_number:
        add     al,'0'
        mov     [number+2],al
        mov     byte [number+3],0
        mov     byte [number+1],'/'
        mov     eax,[info_page]
        add     al,'1'
        mov     [number],al
        canvas_text 480,8,MUTED,number
        ret

; 82-83 share the validity marker in 83. 84 and 87 have their own
; markers. Report missing or invalid feature words as --, never Yes.
draw_feature:
        test    ecx,ecx
        jz      .unknown
        mov     r10d,ecx
        cmp     ecx,82
        jb      .other
        cmp     ecx,84
        jbe     .supported
        mov     ecx,87
        jmp     .valid
.supported:
        cmp     ecx,84
        je      .valid
        mov     ecx,83
        jmp     .valid
.other:
        cmp     ecx,48
        jne     .read
.valid:
        call    id_word
        and     eax,0xc000
        cmp     eax,0x4000
        jne     .unknown
.read:
        mov     ecx,r10d
        call    id_word
        cmp     ax,0xffff
        je      .unknown
        cmp     ecx,76
        jb      .bit
        cmp     ecx,79
        ja      .bit
        test    ax,ax
        jz      .unknown
.bit:
        movzx   edx,byte [r12+2]
        lea     rcx,[no]
        lea     rsi,[yes]
        bt      eax,edx
        cmovc   rcx,rsi
        jmp     .print
.unknown:
        lea     rcx,[unknown]
.print:
        mov     esi,r14d
        mov     edx,INK
        jmp     draw_text

as_type:
        shr     eax,12
        lea     rcx,[parallel]
        test    eax,eax
        jz      .done
        lea     rcx,[serial_ata]
        cmp     eax,1
        jne     unavailable_field
.done:
        ret
as_chs:
        mov     ecx,1
        call    id_word
        call    format_decimal
        mov     byte [rdi-1],'/'
        mov     ecx,3
        call    id_word
        call    format_decimal
        mov     byte [rdi-1],'/'
        mov     ecx,6
        call    id_word
        jmp     as_number
as_chs_mib:
        mov     r10,rax
        mov     ecx,3
        call    id_word
        imul    r10,rax
        mov     ecx,6
        call    id_word
        imul    rax,r10
        shr     rax,11
        jmp     as_number

; IDENTIFY word 106 gates words 117-118 (words per logical sector)
; and its low nibble (logical sectors per physical sector as log2).
logical_bytes:
        mov     ecx,106
        call    id_word
        mov     r11d,eax
        and     eax,0xd000
        cmp     eax,0x5000
        mov     eax,512
        jne     .done
        mov     ecx,117
        call    id_word
        call    read_pair
        add     rax,rax
.done:
        ret

read_pair:
        mov     r10d,eax
        inc     ecx
        call    id_word
        shl     eax,16
        or      eax,r10d
        ret
as_logical:
        call    logical_bytes
        jmp     as_number
as_exponent:
        call    logical_bytes
        call    sector_exponent
        mov     eax,ecx
        jmp     as_number
as_ratio:
        call    logical_bytes
        mov     eax,1
as_physical_value:
        call    sector_exponent
        shl     rax,cl
        jmp     as_number
as_physical:
        call    logical_bytes
        jmp     as_physical_value
sector_exponent:
        mov     ecx,r11d
        and     ecx,15
        and     r11d,0xe000
        xor     edx,edx
        cmp     r11d,0x6000
        cmovne  ecx,edx
        ret
as_capacity_mib:
        call    logical_bytes
        mov     r8,rax
        call    id_capacity
        mul     r8
        shrd    rax,rdx,20
        shr     rdx,20
        jnz     unavailable_field
        jmp     as_number
as_capacity:
        call    id_capacity
        jmp     as_number
as_pair:
        call    read_pair
        jmp     as_number
as_queue:
        cmp     ax,0xffff
        je      unavailable_field
        and     eax,31
        inc     eax
        jmp     as_number
as_high:
        shr     eax,8
        jmp     as_number
as_current:
        test    eax,0x100
        jz      unavailable_field
as_low:
        and     eax,255
        jmp     as_number
as_rate:
        cmp     eax,1
        jne     .rpm
        lea     rcx,[ssd]
        ret
.rpm:
        cmp     eax,0x401
        jb      unavailable_field
        cmp     eax,0xffff
        je      unavailable_field
as_number:
        call    format_decimal
        lea     rcx,[number]
        ret
unavailable_field:
        lea     rcx,[unknown]
        ret

; Mode masks can contain multiple supported values. Never infer that
; the highest supported mode is the mode currently selected.
as_modes:
        cmp     ax,0xffff
        je      unavailable_field
        mov     cl,[r12+2]
        shr     eax,cl
        and     eax,[r12+4]
        jz      unavailable_field
        mov     r10d,eax
        movzx   r11d,byte [r12+3]
.loop:
        shr     r10d,1
        jnc     .skip
        mov     eax,r11d
        call    format_decimal
        mov     byte [rdi-1],','
.skip:
        inc     r11d
        test    r10d,r10d
        jnz     .loop
        mov     byte [rdi-1],0
        lea     rcx,[number]
        ret

macro field index,kind,label,shift:0,base:0,mask:0
        local first
        first db index,0,shift,base
        dd mask
        dq kind
        db label,0
        assert $-first <= FIELD_BYTES
        rb FIELD_BYTES-($-first)
end macro

details:
        field 222,as_type,'Type'
        field 1,as_chs,'CHS (cylinders / heads / sectors)'
        field 1,as_chs_mib,'CHS capacity (MiB, 512-byte sectors)'
        field 60,as_pair,'28-bit addressable logical sectors'
        field 100,as_capacity,'Total number of user addressable logical sectors'
        field 106,as_logical,'Logical sector (bytes)'
        field 106,as_physical,'Physical sector (bytes)'
        field 100,as_capacity_mib,'Capacity (MiB)'
        field 47,as_low,'Maximum sectors per DRQ data block'
        field 59,as_current,'Current sectors per DRQ data block'

        field 75,as_queue,'Maximum queue depth'
        field 80,as_modes,'Major ATA revisions supported',4,4,0x1ff
        field 81,as_number,'Minor revision number'
        field 63,as_modes,'Multiword DMA modes supported',0,0,7
        field 63,as_modes,'Multiword DMA mode selected',8,0,7
        field 88,as_modes,'Ultra DMA modes supported',0,0,0x7f
        field 88,as_modes,'Ultra DMA mode selected',8,0,0x7f
        field 64,as_modes,'Advanced PIO modes supported',0,3,3
        field 217,as_rate,'Nominal media rotation rate (RPM)'
        field 91,as_low,'Current advanced power management value'

        field 89,as_number,'Security erase time (word 89)'
        field 90,as_number,'Enhanced security erase time (word 90)'
        field 92,as_number,'Master Password Identifier'
        field 94,as_high,'Recommended acoustic management value'
        field 94,as_low,'Current automatic acoustic management value'
        field 95,as_number,'Stream Minimum Request Size'
        field 96,as_number,'Streaming Transfer Time - DMA'
        field 97,as_number,'Streaming Access Latency - DMA and PIO'
        field 98,as_pair,'Streaming Performance Granularity'
        field 104,as_number,'Streaming Transfer Time - PIO'
        field 107,as_number,'Inter-seek delay for ISO-7779 acoustic testing (microseconds)'
        field 117,as_pair,'Words per logical sector (117-118)'
        field 106,as_ratio,'Logical sectors per physical sector'
        field 106,as_exponent,'Logical-to-physical exponent (word 106)'
        field 215,as_pair,'NV Cache Size in Logical Blocks'
        field 219,as_low,'Estimated time to spin up (seconds)'
        field 220,as_low,'Write-Read-Verify feature set current mode'
        field 223,as_number,'Transport minor revision'
        field 234,as_number,'DOWNLOAD MICROCODE mode 03h minimum (512-byte units)'
        field 235,as_number,'DOWNLOAD MICROCODE mode 03h maximum (512-byte units)'
DETAIL_PAGES = ($-details)/(FIELD_BYTES*INFO_ROWS)
assert $-details = DETAIL_PAGES*FIELD_BYTES*INFO_ROWS

macro feature supported,enabled,bit,label
        local first
        first db supported,enabled,bit
        rb 13
        db label,0
        assert $-first <= FIELD_BYTES
        rb FIELD_BYTES-($-first)
end macro
commands:
        feature 82,85,14,'NOP command'
        feature 82,85,13,'READ BUFFER command'
        feature 82,85,12,'WRITE BUFFER command'
        feature 82,85,10,'Host Protected Area feature set'
        feature 82,85,9,'DEVICE RESET command'
        feature 82,85,8,'SERVICE interrupt'
        feature 82,85,7,'release interrupt'
        feature 82,85,6,'read look-ahead'
        feature 82,85,5,'volatile write cache'
        feature 82,85,4,'PACKET feature set'
        feature 82,85,3,'Mandatory Power Management feature set'
        feature 82,85,1,'Security feature set'
        feature 82,85,0,'SMART feature set'
        feature 83,86,13,'FLUSH CACHE EXT command'
        feature 83,86,12,'Mandatory FLUSH CACHE command'
        feature 83,86,11,'Device Configuration Overlay feature set'
        feature 83,86,10,'48-bit Address feature set'
        feature 83,86,9,'Automatic Acoustic Management feature set'
        feature 83,86,8,'SET MAX security extension'
        feature 83,86,6,'SET FEATURES subcommand required to spin-up after power-up'
        feature 83,86,5,'Power-Up In Standby feature set'
        feature 83,86,3,'Advanced Power Management feature set'
        feature 83,86,2,'CFA feature set'
        feature 83,86,1,'READ/WRITE DMA QUEUED'
        feature 83,86,0,'DOWNLOAD MICROCODE command'
        feature 84,87,13,'IDLE IMMEDIATE with UNLOAD FEATURE'
        feature 84,87,8,'64-bit World wide name supported'
        feature 84,87,7,'WRITE DMA QUEUED FUA EXT command'
        feature 84,87,6,'WRITE DMA FUA EXT and WRITE MULTIPLE FUA EXT commands'
        feature 84,87,5,'General Purpose Logging feature set'
        feature 84,87,4,'Streaming feature set'
        feature 84,87,3,'Media Card Pass Through Command feature set'
        feature 84,87,2,'Media serial number'
        feature 84,87,1,'SMART self-test'
        feature 84,87,0,'SMART error logging'
        feature 48,0,0,'Trusted Computing feature set'
        feature 49,0,13,'Standby timer values'
        feature 49,0,11,'IORDY'
        feature 49,0,10,'IORDY may be disabled'
        feature 49,0,9,'LBA'
        feature 49,0,8,'DMA'
        feature 76,0,10,'SATA Phy Event Counters'
        feature 76,0,9,'SATA host initiated power management requests'
        feature 76,0,8,'SATA Native Command Queuing'
        feature 76,0,3,'SATA Gen3 Signaling Speed (6.0 Gb/s)'
        feature 76,0,2,'SATA Gen2 Signaling Speed (3.0 Gb/s)'
        feature 76,0,1,'SATA Gen1 Signaling Speed (1.5 Gb/s)'
        feature 78,79,6,'Software Setting Preservation'
        feature 78,79,4,'in-order data delivery'
        feature 78,79,3,'initiating power management'
        feature 78,79,2,'DMA Setup auto-activation'
        feature 78,79,1,'non-zero buffer offsets'
commands_end:
COMMAND_PAGES = ((commands_end-commands)/FIELD_BYTES+INFO_ROWS-1)/INFO_ROWS

; Original SMART ID/name dictionary. Unknown vendor IDs display '?'.
smart_names:
        db 1,'Raw Read Error Rate',0
        db 2,'Throughput Performance',0
        db 3,'Spin Up Time',0
        db 4,'Start/Stop Count',0
        db 5,'Reallocated Sector Count',0
        db 6,'Read Channel Margin',0
        db 7,'Seek Error Rate',0
        db 8,'Seek Time Performance',0
        db 9,'Power-On Hours Count',0
        db 10,'Spin Retry Count',0
        db 11,'Recalibration Retries',0
        db 12,'Device Power Cycle Count',0
        db 13,'Soft Read Error Rate',0
        db 190,'Airflow Temperature (WDC)',0
        db 191,'G-Sense Error Rate',0
        db 192,'Power-Off Retract Cycle',0
        db 193,'Load/Unload Cycle Count',0
        db 194,'Temperature',0
        db 195,'Hardware ECC Recovered',0
        db 196,'Reallocation Events Count',0
        db 197,'Current Pending Sector Count',0
        db 198,'Uncorrectable Sector Count',0
        db 199,'UltraDMA CRC Error Rate',0
        db 200,'Write Error Rate (WD - MultiZone Error Rate)',0
        db 201,'TA Counter Detected (or Soft read error rate ?)',0
        db 202,'TA Counter Increased (or Data Address Mark errors ?)',0
        db 203,'Run out cancel',0
        db 204,'Soft ECC correction',0
        db 205,'Thermal asperity rate (TAR)',0
        db 206,'Flying height',0
        db 207,'Spin high',0
        db 208,'Spin buzz',0
        db 209,'Offline seek performance',0
        db 220,'Disk Shift',0
        db 221,'G-Sense Error Rate (Hitachi - Shock Sense Error Rate)',0
        db 222,'Loaded Hours',0
        db 223,'Load/Unload Retry Count',0
        db 224,'Load Friction',0
        db 225,'Load/Unload Cycle Count',0
        db 226,'Load-in Time',0
        db 227,'Torque Amplification Count',0
        db 228,'Power-Off Retract Count',0
        db 230,'GMR Head Amplitude',0
        db 231,'Temperature',0
        db 240,'Head Flying Hours (Hitachi)',0
        db 250,'Read Error Retry Rate',0
        db 0

; Use enumerated media instead of accessing legacy IDE port pairs from
; user mode. A SMART change still requires the existing confirmation.
draw_control:
        canvas_text 16,77,MUTED,device_label
        mov     eax,[disk_index]
        lea     rdi,[number]
        call    format_decimal
        canvas_text 84,77,INK,number
        canvas_box 128,72,100,26,PANEL
        canvas_text 142,77,INK,next_disk_label
        canvas_box 240,72,144,26,PANEL
        canvas_text 264,77,INK,smart_toggle_label
        canvas_text 16,133,MUTED,identify_tab
        canvas_text 16,169,MUTED,smart_tab
        repeat 2
                canvas_box 80,128+36*(%-1),52,26,PANEL
                canvas_box 140,128+36*(%-1),52,26,PANEL
                canvas_text 90,133+36*(%-1),INK,save_button
                canvas_text 150,133+36*(%-1),INK,load_button
        end repeat
        lea     rsi,[id_path]
        mov     edi,202
        mov     r14d,133
        call    .path
        lea     rsi,[smart_path]
        mov     edi,202
        mov     r14d,169
.path:
        ; Keep compact classic labels for short ASCII names. For long or
        ; UTF-8 names, fit the suffix without cutting a multibyte character.
        xor     eax,eax
.scan:
        cmp     byte [rsi+rax],0
        je      info_label
        cmp     byte [rsi+rax],0x80
        jae     .unicode
        inc     eax
        cmp     eax,70
        jb      .scan
.unicode:
        mov     rcx,rsi
        mov     eax,52
        call    path_display_tail
        mov     esi,r14d
        mov     edx,INK
        jmp     draw_text

control_tab db 'Control',0
device_label db 'Device:',0
next_disk_label db 'Next disk',0
smart_toggle_label db 'SMART on/off',0
save_button db 'Save',0
load_button db 'Load',0
