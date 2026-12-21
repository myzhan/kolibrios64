#include "..\lib\obj\libini.h"

char settings_file[256], proxy_address[256];
dword sections;
// SETTINGS
byte section_seen(dword section, path) {
    if (streq(section,"WebView") && streq(path,ini.path)) sections++;
    return true;
}
void main() {
    load_dll(libini, #lib_init,1);
    LoadIniConfig();
    if (!streq(#proxy_address,"http://proxy/")) return;
    ini_enum_sections stdcall (ini.path, #section_seen);
    if (sections==1) CreateFile(2,"OK","/DL.OK");
}
