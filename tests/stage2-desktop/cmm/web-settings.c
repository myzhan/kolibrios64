#include "../lib/obj/libini.h"

char settings_file[256], proxy_address[256], search_engine[128], image_converter[128];
bool small, show_images=true, show_css=true;
void font_set_small(bool enabled) {
    small=enabled;
}

// SETTINGS
// IsAddress from browser/WebView.c, with its original global input.
char editURL[]="Host.test";
bool IsAddress()
{
    IF (strchr(#editURL, ' ')) RETURN false;
    IF (strchr(#editURL, '.')) RETURN true;
    RETURN false;
}

bool check_strings() {
    char shortcut[]="uUrl=http://Host.test";
    addr data=#shortcut;
    if (!IsAddress() || strchr(#editURL,'.')!=#editURL+4) return false;
    editURL[1]=' ';
    if (IsAddress()) return false;
    if (strstri(data,"URL=")!=data+5 || strstr(data,"http://")!=data+5) return false;
    if (strstr(data,"URL=") || strstr(data,"") || strstri(data,"longer than this text...")) return false;
    if (strrchr(data,'/')!=12 || strrchr(data,'?') || strchr(data,0)) return false;
    if (strrchr(data,0)!=sizeof(shortcut) || strnlen(data,4)!=4 || strnlen(data,0)) return false;
    if (strncmp(data,"uUrl",4) || strncmp("a","ab",2)>=0 || strncmp("b","a",0)) return false;
    strlwr(data);
    return streq(data,"uurl=http://host.test") && !strcmpi(data+12,"Host.TEST");
}
void main() {
    load_dll(libini, #lib_init,1);
    if (!check_strings()) return;
    LoadIniConfig();
    if (!small || show_images || !show_css || proxy_address[0]) return;
    if (!streq(#search_engine,"https://lite.duckduckgo.com/lite/?q=")) return;
    if (!streq(#image_converter,"http://wsrv.nl/?url=")) return;
    ini.SetInt("small_font",0);
    ini.SetString("proxy_address","http://proxy/",13);
    if (ini.GetInt("small_font",1)) return;
    CreateFile(2,"OK","/WEB.OK");
}
