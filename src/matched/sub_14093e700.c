typedef unsigned __int64 u64;
extern "C" { extern char g_141128d00[], g_14108b940[]; extern char *g_141808228; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_140934a10 {
    char d[0x28];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    sub_140934a10();
    void sub_14093cf00(const sub_140934a10 &);
};
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_14093e700(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141128d00, 0x29c5).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            *(int *)(self + 0x10) |= 0x1;
            sub_140934a10 *m = *(sub_140934a10 **)(self + 0x18);
            if (!m) *(sub_140934a10 **)(self + 0x18) = m = new sub_140934a10;
            const sub_140934a10 *s = *(sub_140934a10 *const *)(&from + 0x18);
            m->sub_14093cf00(s ? *s : **(sub_140934a10 **)(g_141808228 + 0x18));
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
