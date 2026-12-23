// Keep the original functions exported by KolibriOS lbaselib.c. Use the
// Lua stack directly; the original one-based VLA accesses overran r[n].
#define number(i) ((int)luaL_checknumber(L,i))
static struct {int x,y,w,h,id;} buttons[256];
static int redraw=1,last_key,last_button,nbuttons;
static int luaB__copen(lua_State *L) {show_console();return 0;}
static int luaB__cclose(lua_State *L) {show_console();return 0;}
static int luaB__cprintf(lua_State *L) {
    int n=lua_gettop(L);
    for(int i=1;i<=n;i++) {
        size_t size;
        const char *s=luaL_tolstring(L,i,&size);
        fwrite(s,1,size,stdout);
        lua_pop(L,1);
    }
    return 0;
}
static int luaB__cgets(lua_State *L) {
    char buf[256];
    if(!fgets(buf,sizeof buf,stdin)) return 0;
    buf[strcspn(buf,"\r\n")]=0;
    lua_pushstring(L,buf);
    return 1;
}
static int luaB__sysexit(lua_State *L) {exit(0);return 0;}
static int luaB__systime(lua_State *L) {lua_pushnumber(L,call(13,3,0,0,0));return 1;}
static int luaB__sysdate(lua_State *L) {lua_pushnumber(L,call(13,0,0,0,0));return 1;}
static int luaB__paintstart(lua_State *L) {nbuttons=0;return 0;}
static int luaB__paintend(lua_State *L) {if(canvas) blit(canvas,width,height);return 0;}
static int luaB__window(lua_State *L) {
    if(!window(number(1),number(2),number(3),number(4),"Lua"))
        return luaL_error(L,"Cannot open Lua graphics window");
    graphic=1;
    unsigned color=number(5)&0xffffff;
    for(int i=0;i<width*height;i++) canvas[i]=color;
    return 0;
}
static int luaB__drawpixel(lua_State *L) {pixel(number(1),number(2),number(3));return 0;}
static int luaB__drawline(lua_State *L) {
    int x=(short)number(1),y=(short)number(2),endx=(short)number(3),endy=(short)number(4);
    int color=number(5),dx=abs(endx-x),dy=-abs(endy-y),err=dx+dy;
    for(;;) {
        pixel(x,y,color);
        if(x==endx && y==endy) break;
        int twice=err*2;
        if(twice>=dy) {err+=dy;x+=x<endx?1:-1;}
        if(twice<=dx) {err+=dx;y+=y<endy?1:-1;}
    }
    return 0;
}
static int luaB__textout(lua_State *L) {
    int x=(short)number(1),y=(short)number(2),ink=number(3);
    const char *s=luaL_checkstring(L,4);
    while(*s && x<width) {glyph(x,y,*s++,ink,1);x+=6;}
    return 0;
}
static int luaB__makebutton(lua_State *L) {
    int x=(short)number(1),y=(short)number(2),w=(short)number(3),h=(short)number(4);
    int id=number(5),ink=number(6);
    if(nbuttons==256) return luaL_error(L,"Too many buttons");
    buttons[nbuttons++]=(typeof(*buttons)){x,y,w,h,id};
    for(int i=y<0?0:y;i<y+h && i<height;i++) for(int j=x<0?0:x;j<x+w && j<width;j++)
        pixel(j,i,i==y || j==x ? 0xffffff : i==y+h-1 || j==x+w-1 ? 0x808080 : ink);
    return 0;
}
static int next_event(lua_State *L,int wait) {
    if(attached) return luaL_error(L,"Launch graphic scripts from the desktop");
    int code=0;
    if(redraw) {redraw=0;code=1;}
    while(!code) {
        long e=call(15,1|2|16|2048,wait?-1:0,0,0);
        if(!e) break;
        if(e<0 || e&16) {last_button=1;code=3;}
        else if(e&1) {
            Input key=sample_input(2);
            if(!(key.extra&128)) {last_key=key.value;code=2;}
        } else if(e&2) {
            Input p=sample_input(3);
            int x=(short)p.value,y=(short)(p.value>>16);
            if(p.extra&256) for(int i=nbuttons-1;i>=0;i--) {
                typeof(*buttons) b=buttons[i];
                if(x>=b.x && x<b.x+b.w && y>=b.y && y<b.y+b.h) {
                    last_button=b.id;code=3;break;
                }
            }
        } else if(e&2048) code=1;
    }
    lua_pushinteger(L,code);return 1;
}
static int luaB__checkevent(lua_State *L) {return next_event(L,0);}
static int luaB__waitevent(lua_State *L) {return next_event(L,1);}
static int luaB__getkey(lua_State *L) {lua_pushinteger(L,last_key);return 1;}
static int luaB__getbutton(lua_State *L) {lua_pushinteger(L,last_button);return 1;}
#undef number
