#include "..\lib\obj\libini.h"

char settings_file[256], proxy_address[256];
dword sections;
// SETTINGS
byte section_seen(dword section, path) {
    if (streq(section,"WebView") && streq(path,ini.path)) sections++;
    return true;
}
bool check_output() {
    char out[5]="ab";
    byte raw[5];
    if (!strcat(#out,#out) || !streq(out,"abab")) return false;
    if (chrcat(#out,'!') || strcpy(#out,"abcde") || !streq(out,"abab")) return false;
    if (!strncpy(#raw,#out+1,2) || !streq(#raw,"ba")) return false;
    if (!strncat(#raw,"123",4) || !streq(#raw,"ba1")) return false;
    if (!chrcat(#raw,'!') || !streq(#raw,"ba1!")) return false;
    if (strncat(#raw,"a",0) || !strcpy(#out,#raw+2) || !streq(out,"1!")) return false;
    if (!strcpy(#out,"abcd") || !strcpy(#out,#out+1) || !streq(out,"bcd")) return false;
    if (!strcpy(#out+3,"!") || strcpy(#out+3,"!!") || !streq(out,"bcd!")) return false;
    dword offset=sizeof(out);
    if (strcpy(#out+offset,"") || !streq(out,"bcd!")) return false;
    ResetDownloadSpeed(10);
    DownloadStatus(1024,209);
    if (speed || netdata_received) return false;
    DownloadStatus(1540*1024,210);
    if (!streq(received_status,"Downloading... 1.5 MB received (770 KB/s)    ")) return false;
    DownloadStatus(1543*1024,510);
    if (speed!=1) return false;
    ResetDownloadSpeed(510);
    DownloadStatus(0xffffffffu,710);
    return streq(received_status,"Downloading... 4095.9 MB received (2097151 KB/s)    ");
}
void main() {
    if (!check_output()) return;
    load_dll(libini, #lib_init,1);
    LoadIniConfig();
    if (!streq(#proxy_address,"http://proxy/")) return;
    ini_enum_sections stdcall (ini.path, #section_seen);
    if (sections==1) CreateFile(2,"OK","/DL.OK");
}
