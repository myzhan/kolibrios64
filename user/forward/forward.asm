; Native main program from develop/examples/pe_forwarded_export.
use64
org 0
include '../common/process.inc'
        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,start
        dq PROCESS_IMAGE_IMPORTS
        dd 1,2,start,0
        dd path
        dd func1,0,name1
        dd func2,0,name2
path db '/PROGRAMS/FORWARDER.K64',0
name1 db 'func1',0
name2 db 'func2',0
start:
        call    qword [rip+func1-.next]
.next:
        call    qword [rip+func2-.done]
.done:
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
        align 8
func1 dq 0
func2 dq 0
