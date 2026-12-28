struct Tag {};
struct E { char d[48]; };
extern "C" void sub_140175be0(void *);
extern void sub_14083ef90(E *, E *, Tag);
struct Arr {
    E *p; __int64 n, cap;
    __forceinline void destroy() {
        sub_14083ef90(p, p + n, Tag());
        if (!(cap & 0x8000000000000000)) { sub_140175be0(p); p = 0; }
    }
};
extern Arr g_1417a8710;
void sub_140fbc790(void) { g_1417a8710.destroy(); }
