/* KTCC link adapter for the two scheme-less addresses in Weather 1.6e.
 * Build with -DK64_HTTP_EXTERNAL -DK64_LIBIMG_EXTERNAL -Dhttp_get=weather_get
 * -Dmain=weather_main weather.c json/json.c k64.c -lhttp -limg. Sources stay
 * separate. HTTPS here requires the configured WebView relay, which sees
 * the complete request. Use the isolated test relay and dummy settings. */
#undef http_get
#undef main
#include <stdlib.h>
#include <sys/ksys.h>
#include <clayer/http.h>

int weather_main(void);

int main(void)
{
    /* Stock Weather never reads a keyboard event. An unread key in
       KTCC remains pending and would prevent refresh button delivery. */
    _ksys_set_event_mask(KSYS_EVM_REDRAW | KSYS_EVM_BUTTON);
    return weather_main();
}

http_msg *weather_get(const char *address, http_msg *id, unsigned flags, const char *extra)
{
    char url[sizeof("https://") + 512];
    int n = snprintf(url, sizeof(url), "https://%s", address);
    if (n < 0 || (size_t)n >= sizeof(url)) exit(1);
    http_msg *msg = http_get(url, id, flags, extra);
    /* The original caller expects a usable handle on return. Never
       downgrade to direct HTTP if the relay is absent or unavailable. */
    if (!msg) exit(1);
    return msg;
}
