static __forceinline bool has_bit(unsigned h, int i) { return (h >> i) & 1; }
extern "C" char *g_1417a8918;
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual unsigned char v4(); };
extern "C" bool sub_140845f60(char *p) {
    if ((*(unsigned *)(p + 0x10) & 0xf) == 0xf) {
        if (has_bit(*(unsigned *)(p + 0x10), 4)) {
            Obj *o = *(Obj **)(p + 0x38);
            if (!o) o = *(Obj **)(g_1417a8918 + 0x38);
            return o->v4() != 0;
        }
        return true;
    }
    return false;
}
