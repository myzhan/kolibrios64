/* Native port of drivers/examples/c_drv/c_drv.c. Function 0 adds two
   32-bit values, with the original x86 wrap-around arithmetic. */
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint64_t request_id, io_code, input_size, output_size;
    uint32_t input[2];
} ioctl_t;

_Static_assert(offsetof(ioctl_t, input) == 32, "native driver request layout");

int service_proc(const ioctl_t *ctl, uint32_t *output)
{
    if (ctl->io_code != 0 || ctl->input_size < sizeof ctl->input ||
        ctl->output_size < sizeof *output)
        return -1;
    *output = ctl->input[0] + ctl->input[1];
    return sizeof *output;
}
