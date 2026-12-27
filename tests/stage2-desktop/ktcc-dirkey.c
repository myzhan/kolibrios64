/* Two independent KTCC clients share only the kernel's directory binding. */
#include <sys/dirkey.h>
#include <sys/ksys.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#define CHECK(x) do { if (!(x)) { \
    printf("failed at line %d, %s\n", __LINE__, #x); return 1; \
} } while (0)

#define TEN "0123456789"
#define FIFTY TEN TEN TEN TEN TEN
#define KEY "app-tools_1" FIFTY "\xd0\x96"
#define ROOT "/APP-tools_1" FIFTY "\x86"
#define PATH "vblk0/1/\x92\xa5\xe1\xe2" FIFTY "z"
#define DIRECT "/\x92\xa5\xe1\xe2" FIFTY "z"
#define FILE_NAME "/DATA.TXT"

static int install(void)
{
    ksys_dir_key_t t = {"app", PATH};
    CHECK(sizeof(t) == 128 && offsetof(ksys_dir_key_t, path) == 64);
    CHECK(sizeof(KEY) == 64 && sizeof(PATH) == 64);
    CHECK(_ksys_set_kernel_dir(NULL) == -11);
    memset(t.key, 'a', sizeof(t.key));
    CHECK(_ksys_set_kernel_dir(&t) == -1);
    strcpy(t.key, "app");
    memset(t.path, 'a', sizeof(t.path));
    CHECK(_ksys_set_kernel_dir(&t) == -1);
    memset(t.path, 0x42, sizeof(t.path));
    t.path[0] = 2;
    t.path[63] = 0; /* half a UTF-16 terminator cannot run into the next object */
    CHECK(_ksys_set_kernel_dir(&t) == -1);
    strcpy(t.path, "");
    CHECK(_ksys_set_kernel_dir(&t) == -1);
    strcpy(t.path, PATH);
    strcpy(t.key, "");
    CHECK(_ksys_set_kernel_dir(&t) == -1);
    strcpy(t.key, "bad/name");
    CHECK(_ksys_set_kernel_dir(&t) == -1);
    strcpy(t.key, "SYS");
    CHECK(_ksys_set_kernel_dir(&t) == -4);
    strcpy(t.key, "k");
    CHECK(_ksys_set_kernel_dir(&t) == -4);
    strcpy(t.key, "vblk0");
    CHECK(_ksys_set_kernel_dir(&t) == -4);
    strcpy(t.key, "taken");
    CHECK(_ksys_set_kernel_dir(&t) == -4);
    strcpy(t.key, "app");
    strcpy(t.path, "\3" "0:/missing");
    CHECK(_ksys_set_kernel_dir(&t) == -3);
    strcpy(t.path, "\3" "0:/key.c");
    CHECK(_ksys_set_kernel_dir(&t) == -1);
    static const char wide[] = {'/',2,'m',0,'i',0,'s',0,'s',0,0,0};
    memcpy(t.path, wide, sizeof(wide));
    CHECK(_ksys_set_kernel_dir(&t) == -3);
    strcpy(t.path, PATH);
    strcpy(t.key, KEY);
    CHECK(!_ksys_set_kernel_dir(&t));
    CHECK(!strcmp(t.key, KEY) && !strcmp(t.path, PATH));
    memset(&t, 0x42, sizeof(t));
    puts("KTCC 30.3 installed");
    return 0;
}

static int access_alias(void)
{
    ksys_dir_key_t second = {"different", "/taken"};
    ksys_bdfe_t physical, alias;
    CHECK(_ksys_set_kernel_dir(&second) == -12);
    CHECK(_ksys_file_info("/different", &alias) == 5);
    CHECK(!_ksys_file_info(ROOT, &alias) && (alias.attributes & 16));
    CHECK(!_ksys_file_info(DIRECT FILE_NAME, &physical));
    CHECK(!_ksys_file_info(ROOT FILE_NAME, &alias));
    CHECK(alias.size == 5 && (alias.attributes & 1));
    CHECK(!memcmp(&alias, &physical, sizeof(alias)));
    CHECK(!_ksys_file_info("\3/" KEY FILE_NAME, &alias));
    CHECK(_ksys_file_info(ROOT "x" FILE_NAME, &alias) == 5);
    CHECK(_ksys_file_info("0:" ROOT FILE_NAME, &alias) == 5);

    unsigned char raw[32 + 560 + 1];
    ksys_readdir_buff_t *h = (ksys_readdir_buff_t *)raw;
    raw[sizeof(raw)-1] = 0x55;
    ksys70_status_t result = _ksys_read_dir(ROOT, 2, KSYS_FILE_UTF8, 1, h);
    CHECK(!result.status && result.rw_bytes == 1);
    CHECK(h->version == 1 && h->num_of_files == 3 && h->blocks == 1);
    CHECK(h->files[0].size == 5 && (h->files[0].attributes & 1));
    CHECK(!strcmp(h->files[0].name, "DATA.TXT") && raw[sizeof(raw)-1] == 0x55);

    char data[5];
    _ksys_setcwd(ROOT);
    result = _ksys_file_read("DATA.TXT", 0, 5, data);
    CHECK(!result.status && result.rw_bytes == 5 && !memcmp(data, "alias", 5));
    CHECK(!_ksys_file_create(ROOT "/new.txt"));
    result = _ksys_file_write("new.txt", 0, 5, "saved");
    CHECK(!result.status && result.rw_bytes == 5);
    CHECK(!_ksys_file_info(DIRECT "/new.txt", &physical) && physical.size == 5);
    CHECK(!_ksys_file_info("/k/STOCK.TXT", &physical) && physical.size == 5);
    puts("KTCC 30.3 reader OK");
    return 0;
}

static int searchap(void)
{
    /* Original SearchAP strips the first slash and uses a fixed key. */
    ksys_dir_key_t t = {"kolibrios", "vblk0/1/taken"};
    ksys_bdfe_t info;
    CHECK(k64_call(13, 186, (long)t.key, (long)"/TAKEN", 0) == -4);
    CHECK(!_ksys_file_info("/kolibrios/STOCK.TXT", &info));
    CHECK(!_ksys_set_kernel_dir(&t));
    CHECK(!_ksys_file_info("/KolibriOS/OLD.TXT", &info) && info.size == 5);
    CHECK(_ksys_file_info("/kolibrios/STOCK.TXT", &info) == 5);
    CHECK(_ksys_file_info("/kolibrios2/OLD.TXT", &info) == 5);
    CHECK(!_ksys_file_info("/k/STOCK.TXT", &info));
    CHECK(!_ksys_file_info("k:/STOCK.TXT", &info));
    CHECK(!_ksys_file_info("0:/KOLIBRIOS/STOCK.TXT", &info));
    CHECK(_ksys_file_info("/k/OLD.TXT", &info) == 5);
    strcpy(t.key, "replacement");
    CHECK(_ksys_set_kernel_dir(&t) == -12);
    CHECK(!_ksys_file_create("/kolibrios/ADDED.TXT"));
    puts("KTCC 30.3 SearchAP OK");
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && !strcmp(argv[1], "searchap")) return searchap();
    return argc == 2 && !strcmp(argv[1], "bind") ? install() : access_alias();
}
