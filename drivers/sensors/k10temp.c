// SPDX-License-Identifier: GPL-2.0-or-later
/* Native service adapter for the original KolibriOS k10temp channel code.
   One syscall takes a coherent node snapshot. Privileged register access
   and model-dependent calibration belong to the kernel. */
#include <stdint.h>
#include <stddef.h>

struct request {
    uint64_t id, code, input_bytes, output_bytes;
    uint32_t node;
};

struct thermal {
    uint32_t flags;
    int tctl, tdie, maximum, critical, hysteresis;
    uint32_t ccd_mask, reserved;
    int ccd[8];
};

_Static_assert(offsetof(struct request, node)==32, "DRIVER_REQUEST_DATA");
_Static_assert(offsetof(struct thermal, ccd)==32 && sizeof(struct thermal)==64, "AMD_THERMAL_SIZE");

enum { have_die=1, have_max=2, have_crit=4, nodes=8 };
enum { hwmon_temp, hwmon_temp_input, hwmon_temp_max, hwmon_temp_crit, hwmon_temp_crit_hyst };
struct device { struct thermal *driver_data; };
static struct thermal node_snapshot;
extern int read_sensor(unsigned node, struct thermal *out);

static int k10temp_is_visible(const struct thermal *s, int type, unsigned attr, int channel)
{
    if (type != hwmon_temp) return 0;
    switch (attr) {
    case hwmon_temp_input:
        if (!channel) return 1;
        if (channel==1) return s->flags & have_die;
        return (unsigned)(channel-2)<8 && (s->ccd_mask & (1u<<(channel-2)));
    case hwmon_temp_max: return s->flags & have_max;
    case hwmon_temp_crit:
    case hwmon_temp_crit_hyst: return s->flags & have_crit;
    default: return 0;
    }
}

static int k10temp_read_temp(struct device *dev, unsigned attr, int channel, long *value)
{
    const struct thermal *s=dev->driver_data;
    switch (attr) {
    case hwmon_temp_input:
        *value=channel==0 ? s->tctl : channel==1 ? s->tdie : s->ccd[channel-2];
        break;
    case hwmon_temp_max: *value=s->maximum; break;
    case hwmon_temp_crit: *value=s->critical; break;
    case hwmon_temp_crit_hyst: *value=s->hysteresis; break;
    default: return -1;
    }
    return 0;
}

/* Original record, read_temp_info and read_all_info from k10temp.c. */
#include "channels.h"
_Static_assert(sizeof(k10temp_out)==52, "K10TEMP_SIZE");

int detect_amd(void)
{
    for (unsigned node=0;node<nodes;++node)
        if (!read_sensor(node,&node_snapshot)) return 0;
    return -1;
}

int service_proc(const struct request *ctl, unsigned char *output)
{
    if (ctl->code || ctl->output_bytes!=sizeof(k10temp_out) ||
        (ctl->input_bytes && ctl->input_bytes!=sizeof(ctl->node))) return -1;
    unsigned node=ctl->input_bytes ? ctl->node : 0;
    if (node>=nodes) return -1;
    if (read_sensor(node,&node_snapshot)) return -7;
    k10temp_device.driver_data=&node_snapshot;
    read_all_info(&k10temp_device);
    k10temp_out.Tmax=read_temp_info(&k10temp_device,hwmon_temp_max,0);
    k10temp_out.Tcrit=read_temp_info(&k10temp_device,hwmon_temp_crit,0);
    k10temp_out.Tcrit_hyst=read_temp_info(&k10temp_device,hwmon_temp_crit_hyst,0);
    for (size_t i=0;i<sizeof(k10temp_out);++i)
        output[i]=((const unsigned char *)&k10temp_out)[i];
    return sizeof(k10temp_out);
}
