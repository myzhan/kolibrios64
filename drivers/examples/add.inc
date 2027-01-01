; Addition service for the original assembly example.
service_proc:
        cmp     qword [rdi+DRIVER_REQUEST_CODE],0
        jne     .fail
        cmp     qword [rdi+DRIVER_REQUEST_INPUT_BYTES],8
        jb      .fail
        cmp     qword [rdi+DRIVER_REQUEST_OUTPUT_BYTES],4
        jb      .fail
        mov     eax,[rdi+DRIVER_REQUEST_DATA]
        add     eax,[rdi+DRIVER_REQUEST_DATA+4]
        mov     [rsi],eax
        mov     eax,4
        ret
.fail:
        or      eax,-1
        ret
