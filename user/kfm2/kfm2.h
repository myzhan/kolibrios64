// Native dual-pane mode from cmm_apps/eolite/Eolite.c and include/gui.h.
// Original misc/kfm2.c enters this mode by changing the executable's name.
// K64 selects it at build time and shares KFM's volume, transfer and dialog code.
enum { SELECTY=10, DDW=110, DEVH=20, COMMANDS=10, OPTIONS=100, ANCESTORS=101,
       BIG=1, STRIPES=2, BOLD=4, BLUE=0x01699c, ACCENT=0x035f8e, EDGE=0x9d9d9d };
#include "../common/path-show.h"
static unsigned choice,ends[PATH_LIMIT/2+1],parents,first_parent;
extern const unsigned char *kfm2_devices(void);
extern const unsigned *kfm2_icons(void), *kfm2_large_icons(void);

static void function_key(unsigned fn);
static void sort_column(Pane *p,unsigned column);
static int key_kfm2(unsigned raw,unsigned ch,unsigned mods);
static int click_kfm2(int xy);
static void begin_parents(void);
