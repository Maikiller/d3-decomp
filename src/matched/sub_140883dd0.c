static __forceinline bool has_bit(unsigned h, int i) { return (h >> i) & 1; }
extern "C" char *g_1417bae80;
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual unsigned char v4(); };
extern "C" bool sub_140883dd0(char *p) {
    if ((*(unsigned *)(p + 0x10) & 0x7) == 0x7) {
        if (has_bit(*(unsigned *)(p + 0x10), 3)) {
            Obj *o = *(Obj **)(p + 0x20);
            if (!o) o = *(Obj **)(g_1417bae80 + 0x20);
            return o->v4() != 0;
        }
        return true;
    }
    return false;
}
