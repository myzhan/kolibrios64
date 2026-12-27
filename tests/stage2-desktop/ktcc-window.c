/* Verify both the native window state and the original KTCC return values.
 * The driver checks keyboard focus, compositing and visibility externally. */
#include <sys/window.h>
#include <sys/ksys.h>
#include <assert.h>

static volatile int ready, stop;
static long pid, worker_id;
static int owner, child;

static int minimized(int slot)
{
    ksys_thread_t t;
    assert(_ksys_thread_info(&t, slot) > 0);
    assert(t.slot_state != KSYS_SLOT_STATE_FREE && t.winx_size && t.winy_size);
    return (t.window_state & 2) != 0;
}

static void worker(void)
{
    _ksys_start_draw();
    _ksys_create_window(260, 165, 330, 220, "Worker", 0xee9a12, 0x34);
    _ksys_end_draw();
    assert(_ksys_get_window_zposition(-1) == KSYS_ZPOS_NORMAL);
    ready = 1;
    while (!stop) {
        if (_ksys_wait_event_timeout(2) != KSYS_EVENT_KEY) continue;
        switch (_ksys_get_key().code) {
        case 'b':
            _ksys_unfocus_window(child);
            break;
        case 'g':
            assert(_ksys_window_remote_control(WIN_MINIMIZE_BY_PID, pid) == 0);
            assert(minimized(owner) && !minimized(child));
            _ksys_set_window_title("Hidden owner");
            break;
        case 'h':
            assert(_ksys_window_remote_control(WIN_RESTORE_BY_PID, pid) == 0);
            assert(!minimized(owner));
            _ksys_set_window_title("Restored owner");
            break;
        case 'u':
            _ksys_unfocus_window(child);
            break;
        }
    }
}

int main(void)
{
    pid = k64_call(10, 1, 0, 0, 0);
    owner = _ksys_get_thread_slot(-1);
    assert(pid > 0 && owner > 0);
    _ksys_start_draw();
    _ksys_create_window(100, 100, 350, 215, "Starting", 0x147dc3, 0x34);
    _ksys_end_draw();
    worker_id = _ksys_create_thread(worker, NULL);
    assert(worker_id > 0xffffffffL);
    while (!ready) _ksys_delay(1);
    child = _ksys_get_thread_slot(worker_id);
    assert(child > 0 && child != owner);
    assert(_ksys_set_window_zposition(-1, KSYS_ZPOS_DESKTOP) == 1);
    assert(_ksys_get_window_zposition(pid) == KSYS_ZPOS_DESKTOP);
    assert(_ksys_set_window_zposition(pid, KSYS_ZPOS_NORMAL) == 1);
    assert(!_ksys_set_window_zposition(0, KSYS_ZPOS_ALWAYS_TOP));
    assert(!_ksys_set_window_zposition(pid, (ksys_zpos_t)2));
    assert(!_ksys_set_window_zposition(pid, (ksys_zpos_t)-3));
    assert(_ksys_window_remote_control(WIN_MINIMIZE_BY_PID, 0) == -1);
    assert(_ksys_window_remote_control(WIN_MINIMIZE_BY_SLOT, 0) == -1);
    assert(_ksys_window_remote_control(WIN_RESTORE_BY_SLOT, 0x100000000L + owner) == -1);
    assert(_ksys_window_remote_control((ksys_win_remote_control_t)4, owner) == -1);
    _ksys_focus_window(owner);
    _ksys_unfocus_window(0);
    _ksys_set_window_title("Ready");
    for (;;) {
        unsigned event = _ksys_wait_event();
        if (event == KSYS_EVENT_BUTTON) _ksys_exit();
        if (event != KSYS_EVENT_KEY) continue;
        switch (_ksys_get_key().code) {
        case 'a':
            _ksys_focus_window(child);
            break;
        case 'c':
            assert(_ksys_set_window_zposition(worker_id, KSYS_ZPOS_ALWAYS_TOP) == 1);
            assert(_ksys_get_window_zposition(worker_id) == KSYS_ZPOS_ALWAYS_TOP);
            assert(_ksys_get_window_zposition(-1) == KSYS_ZPOS_NORMAL);
            _ksys_set_window_title("Top");
            break;
        case 'd':
            assert(_ksys_set_window_zposition(worker_id, KSYS_ZPOS_ALWAYS_BACK) == 1);
            _ksys_focus_window(child);
            assert(_ksys_get_window_zposition(worker_id) == KSYS_ZPOS_ALWAYS_BACK);
            _ksys_minimize_current_window();
            assert(minimized(child) && !minimized(owner));
            _ksys_set_window_title("Minimized");
            break;
        case 'e':
            assert(_ksys_window_remote_control(WIN_RESTORE_BY_SLOT, child) == 0);
            assert(!minimized(child));
            assert(_ksys_get_window_zposition(worker_id) == KSYS_ZPOS_ALWAYS_BACK);
            _ksys_set_window_title("Back");
            break;
        case 'f':
            assert(_ksys_set_window_zposition(worker_id, KSYS_ZPOS_NORMAL) == 1);
            assert(_ksys_window_remote_control(WIN_MINIMIZE_BY_PID, worker_id) == 0);
            assert(minimized(child) && !minimized(owner));
            assert(_ksys_window_remote_control(WIN_RESTORE_BY_PID, worker_id) == 0);
            assert(!minimized(child));
            assert(_ksys_window_remote_control(WIN_MINIMIZE_BY_SLOT, child) == 0);
            assert(minimized(child));
            _ksys_focus_window(child);
            assert(!minimized(child));
            _ksys_set_window_title("Raised");
            break;
        case 'i':
            assert(_ksys_minimize_all_windows() >= 2);
            assert(_ksys_minimize_all_windows() == 0);
            assert(minimized(owner) && minimized(child));
            assert(_ksys_window_remote_control(WIN_RESTORE_BY_SLOT, child) == 0);
            _ksys_focus_window(owner);
            assert(!minimized(owner) && !minimized(child));
            _ksys_set_window_title("Both");
            break;
        case 'j':
            stop = 1;
            while (_ksys_get_thread_slot(worker_id)) _ksys_delay(1);
            assert(_ksys_window_remote_control(WIN_MINIMIZE_BY_PID, worker_id) == -1);
            assert(_ksys_window_remote_control(WIN_MINIMIZE_BY_SLOT, child) == -1);
            assert(!_ksys_set_window_zposition(worker_id, KSYS_ZPOS_ALWAYS_TOP));
            assert(_ksys_get_window_zposition(worker_id) == KSYS_ZPOS_NORMAL);
            _ksys_focus_window(child);
            assert(!minimized(owner));
            _ksys_set_window_title("Passed");
            break;
        }
    }
}
