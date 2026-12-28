struct Tag {};
struct E { char d[40]; };
extern "C" void sub_140175be0(void *);
extern void sub_14044cf40(E *, E *, Tag);
struct Arr {
    E *p; __int64 n, cap;
    __forceinline void destroy() {
        sub_14044cf40(p, p + n, Tag());
        if (!(cap & 0x8000000000000000)) { sub_140175be0(p); p = 0; }
    }
};
extern Arr g_14185e630;
void sub_140fbf7d0(void) { g_14185e630.destroy(); }
