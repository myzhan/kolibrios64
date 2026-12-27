/* Interactive power probe for the disposable guest. */
#include <sys/ksys.h>

int main(void)
{
    _ksys_set_event_mask(KSYS_EVM_KEY);
    _ksys_set_key_input_mode(KSYS_KEY_INPUT_MODE_ASCII);
    _ksys_create_window(100, 100, 350, 120, "Power", 0x223344, 0x34);
    _ksys_shutdown(0);
    _ksys_shutdown(KSYS_SHD_RESTART_KRN);
    _ksys_set_window_title("Power ready");
    if (_ksys_wait_event_timeout(1500) != KSYS_EVENT_KEY) return 1;
    switch (_ksys_get_key().code) {
    case 'r': _ksys_shutdown(KSYS_SHD_REBOOT); break;
    case 'p': _ksys_shutdown(KSYS_SHD_POWEROFF); break;
    }
    return 2;
}
