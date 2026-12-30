extern "C" unsigned long g_141707b10;
extern "C" void *(*g_140fc18f0)(unsigned long);
struct Str {
    char d[0x18];
    Str() {}
    Str(const char *, const char *, int);
    ~Str() { sub_14017db80(); }
    void sub_14017db80();
    const char *sub_14017dce0() const;
};
extern "C" char g_14166ee98;
int sub_1401c4ca0(void *);
void *sub_1401c47b0(void *, int);
float sub_14076e720(void *, int);
Str sub_140173c20(float, int, int, int, int, int);
int sub_140701fe0(int);
Str sub_140701160(int, const char *);
__forceinline const char *CStr(const Str &x) { return x.sub_14017dce0(); }
Str sub_140700af0(const char *, const char *, int);
void sub_140297c40(void *, void *, const char *, int, int, int);
extern "C" void sub_140493900(void *a) {
    int id = sub_1401c4ca0(a);
    if (id != -1) {
        char *o = **(char ***)g_140fc18f0(g_141707b10);
        void **m = *(void ***)(o + 0x198);
        if (m) {
            void *u = sub_1401c47b0(*m, id);
            if (u) {
                float f = sub_14076e720(u, 0xfffff056);
                Str s = sub_140173c20(f, 1, 0, 2, 2, 0);
                const char *p = s.sub_14017dce0();
                Str t(CStr(sub_140701160(sub_140701fe0(0x2ec), "TipHealthGlobeBonus")), p, 0);
                sub_140297c40(&g_14166ee98, a, t.sub_14017dce0(), 1, 0, 1);
            }
        }
    }
}
