#SHS
mkdir /tcc_samples
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/file_io.c -o /tcc_samples/file_io.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/whois.c -o /tcc_samples/whois.bin -lnetwork
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/stdio_test.c -o /tcc_samples/stdio_test.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/basic_gui.c -o /tcc_samples/basic_gui.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/consoleio.c -o /tcc_samples/consoleio.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/dir_example.c -o /tcc_samples/ls_dir.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/http_tcp_demo.c -o /tcc_samples/http_tcp_demo.bin -lnetwork
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/math_test.c -o /tcc_samples/math_test.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/string_test.c -o /tcc_samples/string_test.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/tmpdisk_work.c -o /tcc_samples/tmpdisk_work.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/clayer/boxlib.c -o /tcc_samples/boxlib.bin -lbox_lib
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/clayer/dialog.c -o /tcc_samples/dialog.bin -ldialog
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/clayer/libimg.c -o /tcc_samples/libimg.bin -limg
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/clayer/msgbox.c -o /tcc_samples/msgbox.bin -lmsgbox
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/clayer/rasterworks.c -o /tcc_samples/rasterworks.bin -lrasterworks
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/thread_work.c -o /tcc_samples/thread_work.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/sdltest.c -o /tcc_samples/sdltest.bin -lSDL -lsound
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/shell_test.c -o /tcc_samples/shell_test.bin -lshell
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/libc_test.c -o /tcc_samples/libc_test.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/defgen.c -o /tcc_samples/defgen.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/pipe.c -o /tcc_samples/pipe.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/futex.c -o /tcc_samples/futex.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/atexit_test.c -o /tcc_samples/atexit_test.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/abort_test.c -o /tcc_samples/abort_test.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/strftime_test.c -o /tcc_samples/strftime_test.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/multithread_io.c -o /tcc_samples/multithread_io.bin
run -c /kolibrios/develop/tcc/tcc /kolibrios/develop/tcc/samples/assert_test.c -o /tcc_samples/assert_test.bin
cp /kolibrios/develop/tcc/samples/clayer/logo.png /tcc_samples/logo.png
run -b /programs/eolite.bin /tcc_samples
exit
