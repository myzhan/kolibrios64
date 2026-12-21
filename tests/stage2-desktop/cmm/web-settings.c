#include "../lib/obj/libini.h"

char settings_file[256], proxy_address[256], search_engine[128], image_converter[128];
bool small, show_images=true, show_css=true;
void font_set_small(bool enabled) {
    small=enabled;
}

// SETTINGS
void main() {
    load_dll(libini, #lib_init,1);
    LoadIniConfig();
    if (!small || show_images || !show_css || proxy_address[0]) return;
    if (!streq(#search_engine,"https://lite.duckduckgo.com/lite/?q=")) return;
    if (!streq(#image_converter,"http://wsrv.nl/?url=")) return;
    ini.SetInt("small_font",0);
    ini.SetString("proxy_address","http://proxy/",13);
    if (ini.GetInt("small_font",1)) return;
    CreateFile(2,"OK","/WEB.OK");
}
