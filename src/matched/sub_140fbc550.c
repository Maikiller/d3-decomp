struct Tag {};
struct E { char d[40]; };
extern "C" void sub_140175be0(void *);
extern void sub_140178e20(E *, E *, Tag);
struct Arr {
    E *p; __int64 n, cap;
    __forceinline void destroy() {
        sub_140178e20(p, p + n, Tag());
        if (!(cap & 0x8000000000000000)) { sub_140175be0(p); p = 0; }
    }
};
extern Arr g_1417a86b0;
void sub_140fbc550(void) { g_1417a86b0.destroy(); }
