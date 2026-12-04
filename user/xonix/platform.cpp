extern "C" void xonix_main() {
    rtlSrand(kos_GetSystemClock()); redraw=1;
    kos_Main();
    kos_ExitApp();
}
