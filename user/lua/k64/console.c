/* Included from upstream lbaselib.c in place of the i386 COFF console. */
#include <sys/ksys.h>
#define CONSOLE_INIT(title) ((void)0)
#define _exit2(code) fflush(stdout)
#define kprintf printf
#define kgets(buf,size) fgets(buf,size,stdin)
#define kol_exit() exit(0)
#define kol_paint_start _ksys_start_draw
#define kol_paint_end _ksys_end_draw
#define kol_event_check _ksys_check_event
#define kol_event_wait _ksys_wait_event
#define kol_key_get() (_ksys_get_key().code)
#define kol_btn_get _ksys_get_button
#define kol_system_time_get() (_ksys_get_time().val)
#define kol_system_date_get() (_ksys_get_date().val)
#define kol_wnd_define(x,y,w,h,c) _ksys_create_window(x,y,w,h,"Lua",c,0x13)
#define kol_btn_define _ksys_define_button
#define kol_paint_string(x,y,c,s,n) _ksys_draw_text(s,x,y,n,c)
#define kol_paint_pixel _ksys_draw_pixel
#define kol_paint_line _ksys_draw_line

/* The old drawing callbacks use r[1] through r[n] in an n-element VLA.
 * Read checked arguments directly from Lua's stack. cgets must return
 * the actual string length, not the size of its C pointer. */
#define arg(i) ((int)luaL_checknumber(L, i))
static int luaB__window(lua_State *L)
{
    kol_wnd_define(arg(1), arg(2), arg(3), arg(4), arg(5));
    return 0;
}
static int luaB__makebutton(lua_State *L)
{
    kol_btn_define(arg(1), arg(2), arg(3), arg(4), arg(5), arg(6));
    return 0;
}
static int luaB__textout(lua_State *L)
{
    size_t len;
    const char *text = luaL_checklstring(L, 4, &len);
    kol_paint_string(arg(1), arg(2), arg(3), text, len);
    return 0;
}
static int luaB__drawpixel(lua_State *L)
{
    kol_paint_pixel(arg(1), arg(2), arg(3));
    return 0;
}
static int luaB__drawline(lua_State *L)
{
    kol_paint_line(arg(1), arg(2), arg(3), arg(4), arg(5));
    return 0;
}
#undef arg
static int luaB__cgets(lua_State *L)
{
    char line[256];
    if (!fgets(line, sizeof line, stdin)) return 0;
    lua_pushlstring(L, line, strcspn(line, "\r\n"));
    return 1;
}

/* Only rename the old function definitions. The registration table uses
 * bare identifiers and therefore picks the checked callbacks above. */
#define luaB__window(L) old_window(L)
#define luaB__makebutton(L) old_makebutton(L)
#define luaB__textout(L) old_textout(L)
#define luaB__drawpixel(L) old_drawpixel(L)
#define luaB__drawline(L) old_drawline(L)
#define luaB__cgets(L) old_cgets(L)
