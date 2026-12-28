static __forceinline bool has_bit(unsigned h, int i) { return (h >> i) & 1; }
extern "C" char *g_141809140;
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual unsigned char v4(); };
extern "C" bool sub_140994e70(char *p) {
    if ((*(unsigned *)(p + 0x10) & 0x6) == 0x6) {
        if (has_bit(*(unsigned *)(p + 0x10), 2)) {
            Obj *o = *(Obj **)(p + 0x28);
            if (!o) o = *(Obj **)(g_141809140 + 0x28);
            return o->v4() != 0;
        }
        return true;
    }
    return false;
}
