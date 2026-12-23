; contrib/sdk/samples/cpp_hello/hello.cpp
include '../common/cmm64.inc'
include 'console.inc'
load_console:
        jmp sdk_load
con_set_title:
        jmp sdk_title
con_getch:
        jmp sdk_key
include 'hello_cpp.inc'
