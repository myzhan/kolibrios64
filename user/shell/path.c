/* Path handling shared by Shell and CMD. A native path has room for
 * 4095 bytes and its NUL. Only names in the device namespace fold case. */
enum { PATH_BYTES = 4096 };

static int path_fits(const char *s)
{
    if (s && *s)
        for (unsigned i = 1; i < PATH_BYTES; ++i)
            if (!s[i]) return 1;
    return 0;
}

static const char *path_prefix(const char *s, const char *prefix)
{
    while (*prefix) {
        char c = *s++;
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c != *prefix++) return 0;
    }
    return s;
}

static int path_name(const char *s, const char *name)
{
    const char *end = path_prefix(s, name);
    return end && (!*end || *end == '/');
}

/* Match fs_device_prefix and fs_path_volume. A complete component is
 * required, so an ordinary directory such as hd0backup keeps its volume. */
static int path_device(const char *s)
{
    if (path_name(s, "rd")) return 1;
    const char *p;
    if ((p = path_prefix(s, "vd")) || (p = path_prefix(s, "cd")) ||
        (p = path_prefix(s, "sr")) || (p = path_prefix(s, "tmp")))
        return p[0] >= '0' && p[0] <= '9' && (!p[1] || p[1] == '/');

    if (!(p = path_prefix(s, "hd")) && !(p = path_prefix(s, "sd")) &&
        !(p = path_prefix(s, "usbhd")) && !(p = path_prefix(s, "nvme")) &&
        !(p = path_prefix(s, "vblk")) && !(p = path_prefix(s, "mmc"))) return 0;
    if (*p < '0' || *p > '9') return 0;
    unsigned id = 0;
    do {
        id = id * 10 + (*p++ - '0');
        if (id > 65535) return 0;
    } while (*p >= '0' && *p <= '9');
    return !*p || *p == '/';
}

/* An explicit 0:/ prefix bypasses the SearchAP binding. Do not add it
 * when displaying an unqualified alias or physical device path. */
int shell_volume_zero(const char *path)
{
    return path && *path == '/' && !path_name(path+1, "k") &&
           !path_name(path+1, "kolibrios") && !path_device(path+1);
}

/* Append components without a scratch buffer or recursion. floor is the
 * number of bytes retained even when ".." occurs at the volume root. */
static int path_append(char *out, int used, int floor, const char *s)
{
    while (*s) {
        if (*s == '/') { ++s; continue; }
        const char *part = s;
        while (*s && *s != '/') ++s;
        int n = s - part;
        if (part[0] == '.') {
            if (n == 1) continue;
            if (n == 2 && part[1] == '.') {
                while (used > floor && out[used-1] != '/') --used;
                if (used > floor) --used;
                continue;
            }
        }
        int slash = out[used-1] != '/';
        if (n + slash >= PATH_BYTES - used) return -1;
        if (slash) out[used++] = '/';
        while (part < s) out[used++] = *part++;
    }
    return used;
}

/* The caller provides independent command, current directory and result
 * buffers. Relative paths inherit the directory. Absolute paths inherit
 * only its volume, except for global devices and distribution aliases. */
/* Return the trailing NUL so cp and mv can append the source basename. */
char *shell_path(char *out, const char *source, const char *cwd)
{
    if (!out || !path_fits(source) || !path_fits(cwd)) return 0;
    const char *root = "/";
    int floor = 1;
    const char *parent = 0;
    if (source[1] == ':') {
        if (source[2] != '/') return 0;
        root = source;
        floor = 3;
        source += 3;
    } else {
        int absolute = *source == '/';
        int qualified = cwd[1] == ':';
        const char *base = cwd + (qualified ? 2 : 0);
        if (*base++ != '/') return 0;
        if (absolute) {
            while (*source == '/') ++source;
        } else {
            parent = base;
        }

        if (absolute && path_name(source, "k")) {
            root = "k:/";
            floor = 3;
            ++source;
        } else if (absolute && path_name(source, "kolibrios")) {
            root = "/kolibrios";
            floor = 10;
            source += 9;
        } else if (!absolute || !path_device(source)) {
            if (!qualified && path_name(base, "kolibrios")) {
                root = "/kolibrios";
                floor = 10;
                if (parent) parent += 9;
            } else if (!qualified && path_name(base, "k")) {
                root = "k:/";
                floor = 3;
                if (parent) ++parent;
            } else if (qualified && (!absolute || cwd[0] != '0')) {
                root = cwd;
                floor = 3;
            }
        }
    }
    for (int i = 0; i < floor; ++i) out[i] = root[i];
    int used = parent ? path_append(out, floor, floor, parent) : floor;
    if (used < 0) return 0;
    used = path_append(out, used, floor, source);
    if (used < 0) return 0;
    out[used] = 0;
    return out + used;
}
