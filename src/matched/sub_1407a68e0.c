typedef unsigned __int64 u64;
extern "C" { extern char g_1410b49a0[], g_14108b940[]; extern char *g_14178f6e0; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_140861240 {
    char d[0xa8];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    sub_140861240();
    void sub_1408640d0(const sub_140861240 &);
};
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_1407a68e0(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x3f18).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            *(int *)(self + 0x10) |= 0x1;
            sub_140861240 *m = *(sub_140861240 **)(self + 0x18);
            if (!m) *(sub_140861240 **)(self + 0x18) = m = new sub_140861240;
            const sub_140861240 *s = *(sub_140861240 *const *)(&from + 0x18);
            m->sub_1408640d0(s ? *s : **(sub_140861240 **)(g_14178f6e0 + 0x18));
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
