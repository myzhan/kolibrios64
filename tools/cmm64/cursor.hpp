// lib/cursor.h. The caller owns a native handle until Delete. Restore
// only deselects the handle so a tool can be re-entered without a leak.
struct CustomCursor {
    long CursorPointer;
    long Load(addr data,unsigned bytes) {
        if (!CursorPointer && data && bytes) {
            long handle=cmm_call(13,177,data,1,bytes);
            if (handle>0) CursorPointer=handle;
        }
        return CursorPointer;
    }
    long Set() { return cmm_call(13,178,CursorPointer,0,0); }
    long Restore() { return cmm_call(13,178,0,0,0); }
    void Delete() {
        if (CursorPointer && !cmm_call(13,179,CursorPointer,0,0)) CursorPointer=0;
    }
};
