// Weather 1.6e, native port of programs/other/Weather/weather.c
// Copyright (C) 2019-2021 Logaev Maxim (turbocat2001), GPLv2.
// The native HTTP client is asynchronous. Only publish a complete observation,
// retaining the previous one on network errors and during refresh.
struct open_weather_data {
    char city[100];
    int wind_speed, wind_deg, pressure, humidity;
    char weath_desc[100];
    int visibility, timezone;
    char image_code[4];
    int temp;
    char unit;
    int meteo;
} myw;

enum { IDLE_STAGE, CITY, REPORT, ICON };
// The city and description allow 99 bytes each. Reserve another 12
// cells for the UTC suffix, including fractional-hour offsets.
enum { W = 304, MAX_W = 32 + (99 + 12)*8, H = 248 };
enum { REFRESH_WIDTH = 120, REFRESH_TOP = 192, REFRESH_HEIGHT = 30 };
unsigned frame[H*MAX_W], colors[10], pixels[128*128];
int frame_w, refresh_left;
extern int resize_weather(int width);
enum { WIRE_LIMIT = 65536, JSON_GUARD = 16 };
char weather_url[4096], wire[WIRE_LIMIT + JSON_GUARD];
unsigned wire_size, interval_ticks;
static char city[100], token[128], lang[3], selected[100], unit;
static int meteo, proxy, stage, locale, icon_width, icon_height;
static const char *notice;
extern long load_bounded(const char *, char *, long);
extern int decode_icon(void);
extern void draw_text(int, int, unsigned, const char *);

static int equal(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static char *append(char *p, const char *s) {
    while (*s) *p++ = *s++;
    *p = 0;
    return p;
}

static char *number(char *p, int v) {
    if (v < 0) { *p++ = '-'; v = -v; }
    if (v >= 10) p = number(p, v/10);
    *p++ = '0' + v%10;
    *p = 0;
    return p;
}

static char *encode(char *p, const unsigned char *s) {
    static const char hex[] = "0123456789ABCDEF";
    for (; *s; s++) {
        unsigned c = *s;
        if (isdigit(c) || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            c == '.' || c == '-' || c == '_' || c == '~') *p++ = c;
        else { *p++ = '%'; *p++ = hex[c >> 4]; *p++ = hex[c & 15]; }
    }
    *p = 0;
    return p;
}

static json_value *document(unsigned n) {
    if (!n || n > WIRE_LIMIT) return 0;
    for (unsigned i = 0; i < n; i++) if (!wire[i]) return 0;
    memset(wire+n, 0, JSON_GUARD);
    arena_used = 0;
    json_settings settings = {0};
    settings.mem_alloc = allocate;
    settings.mem_free = discard;
    json_value *root = json_parse_ex(&settings, wire, n, 0);
    return root && root->type == json_object ? root : 0;
}

static json_value *field(json_value *obj, const char *key) {
    if (obj && obj->type == json_object)
        for (unsigned i = 0; i < obj->u.object.length; i++) {
            json_object_entry *e = &obj->u.object.values[i];
            if (equal(e->name, key) && e->name_length == __builtin_strlen(key)) return e->value;
        }
    return 0;
}

static json_value *first(json_value *arr) {
    return arr && arr->type == json_array && arr->u.array.length ? arr->u.array.values[0] : 0;
}

static int read_string(char *out, unsigned size, json_value *v) {
    if (!v || v->type != json_string || v->u.string.length >= size) return 0;
    for (unsigned i=0; i<v->u.string.length; i++)
        if ((unsigned char)v->u.string.ptr[i] < 32) return 0;
    append(out, v->u.string.ptr);
    return 1;
}

static int enabled(json_value *v) {
    return v && v->type == json_boolean && v->u.boolean;
}

static double numeric(json_value *v) {
    return v && v->type == json_integer ? (double)v->u.integer :
           v && v->type == json_double ? v->u.dbl : 1.e20;
}

static int measure(json_value *v, int min, int max, int *out) {
    double d = numeric(v);
    if (!(d >= min && d <= max)) return 0;
    *out = (int)d;
    return 1;
}

static int stop(const char *reason) {
    stage = IDLE_STAGE;
    notice = reason;
    return 0;
}

static char *endpoint(const char *path) {
    return append(append(weather_url, proxy ? "https://" : "http://"), path);
}

int refresh_weather(void) {
    // A malformed user file must be reported, not silently replaced by
    // another location or another account. Fall back only on FS_ENOENT.
    static const char *const paths[] = {"/SETTINGS/WEATHER.JSON",
        "/KOLIBRIOS/SETTINGS/WEATHER.JSON", "/SYS/SETTINGS/WEATHER.JSON"};
    long n = -3;
    for (unsigned i = 0; i < sizeof paths / sizeof *paths && n == -3; i++)
        n = load_bounded(paths[i], wire, 8192);
    json_value *cfg = n > 0 ? document(n) : 0;
    interval_ticks = 0;
    *token = 0;
    append(lang, "en");
    json_value *c = field(cfg, "Celsius"), *t = field(cfg, "Token");
    json_value *l = field(cfg, "Lang"), *a = field(cfg, "AutoUpdate");
    if (!read_string(city, sizeof city, field(cfg, "Location")) || !*city ||
        (c && c->type != json_boolean) || (t && !read_string(token, sizeof token, t)) ||
        (l && (!read_string(lang, sizeof lang, l) || !lang[1])) ||
        (a && (a->type != json_integer || a->u.integer < 0 || a->u.integer > 715827)))
        return stop("Check WEATHER.JSON");
    if (a) interval_ticks = a->u.integer * 6000;
    locale = equal(lang, "ru") ? 1 : equal(lang, "de") ? 2 : 0;
    unit = !c ? 'K' : enabled(c) ? 'C' : 'F';
    proxy = enabled(field(cfg, "UseProxy"));
    meteo = !*token && enabled(field(cfg, "OpenMeteo"));
    // URL_MAX=4095. Location and Token are bounded above even when every
    // input byte becomes a three-byte escape. Never log or display the URL.
    if (meteo) {
        char *p = endpoint("geocoding-api.open-meteo.com/v1/search?name=");
        p = encode(p, (unsigned char *)city);
        append(append(p, "&count=1&language="), lang);
        stage = CITY;
    } else {
        if (!*token) return stop("OpenWeather token missing");
        if (!proxy && !enabled(field(cfg, "AllowInsecureHTTP")))
            return stop("Set UseProxy or AllowInsecureHTTP");
        char *p = endpoint("api.openweathermap.org/data/2.5/weather?q=");
        p = encode(p, (unsigned char *)city);
        p = encode(append(p, "&appid="), (unsigned char *)token);
        p = append(append(p, "&units="), unit == 'C' ? "metric" : unit == 'F' ? "imperial" : "standard");
        append(append(p, "&lang="), lang);
        stage = REPORT;
    }
    notice = "Updating...";
    return 1;
}

static char *coord(char *p, double d) {
    if (d < 0) { *p++ = '-'; d = -d; }
    int v = (int)(d * 100000 + .5);
    p = number(p, v/100000);
    *p++ = '.';
    for (int k=10000; k; k/=10) *p++ = '0' + v/k%10;
    *p = 0;
    return p;
}

static int forecast(json_value *root) {
    json_value *place = first(field(root, "results"));
    double x = numeric(field(place, "latitude")), y = numeric(field(place, "longitude"));
    if (!(x >= -90 && x <= 90 && y >= -180 && y <= 180) ||
        !read_string(selected, sizeof selected, field(place,"name")) || !*selected)
        return stop("Location not found");
    char *p = coord(endpoint("api.open-meteo.com/v1/forecast?latitude="), x);
    p = coord(append(p, "&longitude="), y);
    p = append(p, "&timezone=auto&current=temperature_2m,relative_humidity_2m,weather_code,"
                  "pressure_msl,wind_speed_10m,wind_direction_10m,visibility,is_day&wind_speed_unit=");
    append(p, unit == 'F' ? "mph&temperature_unit=fahrenheit" : "ms");
    stage = REPORT;
    return 1;
}

static int condition(struct open_weather_data *w, int code, int day) {
    static const struct { int min, max; const char *icon, *label[3]; } map[] = {
        {0,0,"01",{"Clear sky","Ясно","Klar"}},
        {1,1,"02",{"Mainly clear","Малооблачно","Meist klar"}},
        {2,2,"03",{"Partly cloudy","Переменная облачность","Teilweise bewölkt"}},
        {3,3,"04",{"Overcast","Пасмурно","Bedeckt"}},
        {45,48,"50",{"Fog","Туман","Nebel"}},
        {51,57,"09",{"Drizzle","Морось","Nieselregen"}},
        {61,67,"10",{"Rain","Дождь","Regen"}},
        {71,77,"13",{"Snow","Снег","Schnee"}},
        {80,82,"09",{"Rain showers","Ливень","Regenschauer"}},
        {85,86,"13",{"Snow showers","Снегопад","Schneeschauer"}},
        {95,99,"11",{"Thunderstorm","Гроза","Gewitter"}},
    };
    for (unsigned i=0; i<sizeof map/sizeof *map; i++)
        if (code >= map[i].min && code <= map[i].max) {
            append(w->weath_desc, map[i].label[locale]);
            append(append(w->image_code, map[i].icon), day ? "d" : "n");
            return 1;
        }
    return 0;
}

static int observation(json_value *root) {
    struct open_weather_data w = {0};
    w.meteo = meteo;
    w.unit = unit;
    json_value *main = field(root, meteo ? "current" : "main");
    json_value *wind = meteo ? main : field(root, "wind");
    double temp = numeric(field(main, meteo ? "temperature_2m" : "temp"));
    if (!(temp >= -250 && temp <= 500) ||
        !measure(field(main, meteo ? "pressure_msl" : "pressure"), 0, 2000, &w.pressure) ||
        !measure(field(main, meteo ? "relative_humidity_2m" : "humidity"), 0, 100, &w.humidity) ||
        !measure(field(root, meteo ? "utc_offset_seconds" : "timezone"), -86400, 86400, &w.timezone))
        return 0;
    w.temp = (int)(meteo && unit == 'K' ? temp + 273.15 : temp);
    w.visibility = w.wind_speed = w.wind_deg = -1;
    measure(field(meteo ? main : root, "visibility"), 0, 1000000, &w.visibility);
    measure(field(wind, meteo ? "wind_speed_10m" : "speed"), 0, 1000, &w.wind_speed);
    measure(field(wind, meteo ? "wind_direction_10m" : "deg"), 0, 360, &w.wind_deg);
    if (meteo) {
        int code, day;
        if (!measure(field(main, "weather_code"),0,99,&code) ||
            !measure(field(main,"is_day"),0,1,&day) || !condition(&w,code,day)) return 0;
        append(w.city, selected);
    } else {
        json_value *weather = first(field(root, "weather"));
        if (!read_string(w.city, sizeof w.city, field(root,"name")) || !*w.city ||
            !read_string(w.weath_desc, sizeof w.weath_desc, field(weather,"description"))) return 0;
        char *s = w.image_code;
        if (!read_string(s, 4, field(weather, "icon")) || !isdigit(*s) || !isdigit(s[1]) ||
            (s[2] != 'd' && s[2] != 'n')) *s = 0;
    }
    myw = w;
    icon_width = 0;
    return 1;
}

int received(int ok, int status) {
    if (stage == ICON) {
        int size = ok ? decode_icon() : 0;
        icon_width = size & 65535;
        icon_height = size >> 16;
        return stop(0);
    }
    if (!ok) return stop(status == 401 ? "Invalid OpenWeather token" :
                         status == 404 ? "Location not found" :
                         status == 429 ? "Request limit reached" : "Connection error");
    json_value *root = document(wire_size);
    if (!root) return stop("Invalid weather response");
    if (stage == CITY) return forecast(root);
    if (!observation(root)) return stop("Incomplete weather response");
    if (!*myw.image_code) return stop(0);
    append(append(endpoint("openweathermap.org/img/w/"), myw.image_code), ".png");
    stage = ICON;
    notice = 0;
    return 1;
}

// Stretch the original 50px PNG to the stock 64px box after alpha blending.
static unsigned blend(unsigned a, unsigned b, unsigned t) {
    unsigned rb = ((a & 0xff00ff)*(256-t) + (b & 0xff00ff)*t) >> 8;
    unsigned g = ((a & 0xff00)*(256-t) + (b & 0xff00)*t) >> 8;
    return (rb & 0xff00ff) | (g & 0xff00);
}

static void draw_icon(void) {
    for (int y=0; y<64; y++) {
        int v = y*(icon_height-1)*256/63;
        unsigned *a = pixels + (v>>8)*icon_width;
        unsigned *b = a + ((v>>8)+1 < icon_height ? icon_width : 0);
        for (int x=0; x<64; x++) {
            int u = x*(icon_width-1)*256/63;
            int i = u>>8, j = i+1 < icon_width ? i+1 : i;
            frame[(y+37)*frame_w+x+10] = blend(blend(a[i], a[j], u&255),
                                      blend(b[i], b[j], u&255), v&255);
        }
    }
}

static const char *const labels[][6] = {
    {"Pressure:", "Humidity:", "Wind speed:", "Wind direction:", "Visibility:", "Refresh"},
    {"Давление:", "Влажность:", "Скорость ветра:", "Направление ветра:", "Видимость:", "Обновить"},
    {"Druck:", "Luftfeuchtigkeit:", "Windgeschwindigkeit:", "Windrichtung:", "Sichtbarkeit:", "Aktualisieren"}
};

static void bold(int x, int y, const char *text) {
    draw_text(x,y,colors[8],text);
    draw_text(x+1,y,colors[8],text);
}

// text.inc emits one 8px cell per UTF-8 code point.
static int text_width(const char *s) {
    int width = 0;
    for (; *s; s++) if ((*s & 192) != 128) width += 8;
    return width;
}

void paint_weather(void) {
    char buf[144];
    int title_width = text_width(city);
    if (*myw.city) {
        int offset = myw.timezone/60;
        char *p = append(append(buf, myw.city), offset < 0 ? " (UTC-" : " (UTC+");
        if (offset < 0) offset = -offset;
        p = number(p, offset/60);
        if (offset%60) p = number(append(p, offset%60 < 10 ? ":0" : ":"), offset%60);
        append(p, ")");
        title_width = text_width(buf);
        int desc_width = text_width(myw.weath_desc);
        if (desc_width > title_width) title_width = desc_width;
    }
    int width = title_width + 32;
    if (width < W) width = W;
    if (width > MAX_W) width = MAX_W;
    if (!frame_w) frame_w = W;
    if (width != frame_w && resize_weather(width)) frame_w = width;
    for (int i=0; i<H*frame_w; i++) frame[i] = colors[5];
    if (*myw.city) {
        bold(16,4,buf);
        bold(16,22,myw.weath_desc);
        if (icon_width) draw_icon();
        char *p = append(number(buf, myw.temp),"°");
        *p++ = myw.unit;
        *p = 0;
        bold(102,58,buf);
        const int values[] = {myw.pressure,myw.humidity,myw.wind_speed,myw.wind_deg,myw.visibility};
        const char *units[] = {locale==1 ? " гПа" : " hPa"," %",
            myw.unit == 'F' ? " mph" : locale==1 ? " м/с" : " m/s","°",locale==1 ? " м" : " m"};
        for (int i=0; i<5; i++) {
            draw_text(16,100+i*18,colors[8],labels[locale][i]);
            if (values[i] < 0) append(buf,"-");
            else append(number(buf,values[i]),units[i]);
            draw_text(190,100+i*18,colors[8],buf);
        }
    } else if (*city) bold(16,8,city);

    refresh_left = (frame_w-REFRESH_WIDTH)/2;
    for (int y=REFRESH_TOP; y<REFRESH_TOP+REFRESH_HEIGHT; y++)
        for (int x=refresh_left; x<refresh_left+REFRESH_WIDTH; x++) frame[y*frame_w+x] = colors[6];
    const char *label = labels[locale][5];
    draw_text((frame_w-text_width(label))/2,199,colors[7],label);
    draw_text(12,227,colors[8],notice ? notice :
              myw.meteo ? "Open-Meteo / OpenWeather icons" : "OpenWeather");
}
