#include "../lib/fs.h"
#include "../lib/collection.h"

char picture[]="/CACHE/PIX.BIN";
char sheet[]="/CACHE/SITE.CSS";
char missing[]="/CACHE/NONE";
char empty[]="/CACHE/EMPTY";

void main() {
    dword data, size;
    char part[4];
    if (CreateDir("/CACHE") || !dir_exists("/CACHE") || !real_dir_exists("/CACHE")) return;
    if (file_exists(#missing) || cache2_add(missing,missing,0)) return;
    if (CreateFile(0,0,#empty) || !file_exists(#empty)) return;
    if (cache2_add(empty,empty,0) || file_exists(#empty)) return;
    if (CreateFile(9,"obsolete!",#sheet) || CreateFile(5,"aXcde",#sheet)) return;
    if (WriteFile(1,1,"b",#sheet) || ReadFile(1,3,#part,#sheet)) return;
    if (part[0]!='b' || part[1]!='c' || part[2]!='d') return;
    if (!ReadFile(4,3,#part,#sheet) || part[0]!='e') return;
    read_file(#sheet, #data, #size);
    if (!data || size!=5 || DSBYTE[data+1]!='b' || DSBYTE[data+5]) return;
    free(data);
    read_file(#missing, #data, #size);
    if (data || size) return;
    if (!cache2_add(sheet,sheet,1) || !cache2_add(sheet,sheet,1)) return;
    if (cache2.url.count!=1 || cache2.total_size!=5) return;
    if (CreateFile(1,"x",#picture) || WriteFile(262144,1,"y",#picture) || !cache2_add(picture,picture,0)) return;
    cache2_drop_big();
    if (cache2_is_contain(picture) || file_exists(#picture)) return;
    if (cache2.total_size!=5 || !cache2_is_contain(sheet)) return;
    load_dll(libini, #lib_init,1);
    ini_enum_keys stdcall ("/INDEX.INI", "css", #_cache2_load_css);
    ini_enum_keys stdcall ("/INDEX.INI", "img", #_cache2_load_sections);
    char url[]="https://site/a?x=y";
    if (!cache2_is_contain(url) || !cache2.css.get(cache2.cur)) return;
    if (!cache2_is_contain(picture) || cache2.css.get(cache2.cur)) return;
    if (cache2.total_size!=15) return;
    CreateFile(2,"OK","/CACHE/PASS");
}
