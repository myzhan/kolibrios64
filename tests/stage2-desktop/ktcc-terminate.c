/* All live targets belong to this test or its own child. */
#include <sys/terminate.h>
#include <sys/ksys.h>
#include <stdio.h>

#define CHECK(expr) do { if (!(expr)) { \
    printf("failed at line %d, %s\n", __LINE__, #expr); return 1; \
} } while (0)

static volatile int entered, unexpected_return;
static volatile unsigned counter;

static void sleeper(void)
{
    entered = 1;
    for (;;) _ksys_delay(500);
}

static void spinner(void)
{
    entered = 1;
    for (;;) ++counter;
}

static void self_exit(void)
{
    entered = 1;
    _ksys_kill_by_pid(_ksys_get_tid());
    unexpected_return = 1;
}

static int wait_for_entry(void)
{
    for (int i = 0; i < 200 && !entered; ++i) _ksys_delay(1);
    return entered;
}

static int local_workers(void)
{
    long self = _ksys_get_tid(), pid = k64_call(10, 1, 0, 0, 0);
    int owner = _ksys_get_thread_slot(self);
    ksys_thread_t info;
    CHECK(pid > 0 && self > 0xffffffffL && owner > 0);
    CHECK(_ksys_kill_by_pid(0) == -1);
    CHECK(_ksys_kill_by_pid(-1) == -1);
    CHECK(_ksys_kill_by_pid(pid) == -1);
    CHECK(_ksys_kill_by_pid(self) == -1);
    _ksys_kill_by_slot(owner);
    _ksys_kill_by_slot(0);
    _ksys_kill_by_slot(-1);
    _ksys_kill_by_slot(0x7fffffff);

    long old = _ksys_create_thread(sleeper, NULL);
    CHECK(old > 0xffffffffL && wait_for_entry());
    int slot = _ksys_get_thread_slot(old);
    CHECK(slot > 0 && slot != owner);
    CHECK(!_ksys_kill_by_pid(old));
    CHECK(!_ksys_get_thread_slot(old));
    CHECK(_ksys_thread_info(&info, slot) >= 0 && info.slot_state == KSYS_SLOT_STATE_FREE);
    _ksys_kill_by_slot(slot);

    entered = 0;
    long current = _ksys_create_thread(spinner, NULL);
    CHECK(current > 0xffffffffL && current != old && wait_for_entry());
    CHECK(_ksys_get_thread_slot(current) == slot);
    CHECK(_ksys_kill_by_pid(old) == -1);
    CHECK(_ksys_thread_info(&info, slot) >= 0 && info.pid == current);
    _ksys_kill_by_slot(slot);
    CHECK(!_ksys_get_thread_slot(current));
    unsigned stopped = counter;
    _ksys_delay(2);
    CHECK(counter == stopped && _ksys_kill_by_pid(current) == -1);

    entered = 0;
    long tid = _ksys_create_thread(self_exit, NULL);
    CHECK(tid > 0xffffffffL && wait_for_entry());
    for (int i = 0; i < 200 && _ksys_get_thread_slot(tid); ++i) _ksys_delay(1);
    CHECK(!_ksys_get_thread_slot(tid) && !unexpected_return);
    CHECK(_ksys_get_tid() == self && _ksys_get_thread_slot(pid) == owner);
    return 0;
}

static int child_process(int by_slot)
{
    long pid = _ksys_exec("/killtest.bin", "child");
    CHECK(pid > 0 && pid != k64_call(10, 1, 0, 0, 0));
    int main_slot = _ksys_get_thread_slot(pid);
    ksys_thread_t main, worker;
    CHECK(main_slot > 0 && _ksys_thread_info(&main, main_slot) >= 0);
    CHECK(main.pid == k64_call(10, 37, pid, 0, 0));
    long tid = 0;
    for (int i = 0; i < 200 && tid <= 0; ++i) {
        _ksys_delay(1);
        tid = k64_call(10, 37, pid, 1, 0);
    }
    CHECK(tid > 0xffffffffL);
    int slot = _ksys_get_thread_slot(tid);
    CHECK(slot > 0 && slot != main_slot && _ksys_thread_info(&worker, slot) >= 0);
    CHECK(worker.pid == tid && k64_call(10, 36, tid, 0, 0) == pid);
    if (by_slot) _ksys_kill_by_slot(slot);
    else CHECK(!_ksys_kill_by_pid(worker.pid));
    CHECK(!_ksys_get_thread_slot(tid) && _ksys_kill_by_pid(tid) == -1);
    CHECK(_ksys_get_thread_slot(pid) == main_slot);
    if (by_slot) _ksys_kill_by_slot(main_slot);
    else CHECK(!_ksys_kill_by_pid(pid));

    /* The kernel closes the whole process on its next scheduling turn. */
    long status = -12;
    for (int i = 0; i < 200 && status == -12; ++i) {
        _ksys_delay(1);
        status = k64_call(10, 5, pid, 0, 0);
    }
    CHECK(!status && !_ksys_get_thread_slot(pid));
    CHECK(_ksys_kill_by_pid(main.pid) == -1 && _ksys_kill_by_pid(pid) == -1);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && argv[1][0] == 'c') {
        if (_ksys_create_thread(spinner, NULL) <= 0) return 2;
        for (;;) _ksys_delay(500);
    }
    CHECK(!local_workers());
    CHECK(!child_process(0));
    CHECK(!child_process(1));
    puts("KTCC terminate OK");
    return 0;
}
