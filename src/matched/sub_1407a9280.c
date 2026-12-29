typedef unsigned __int64 u64;
extern "C" { extern char g_1410b49a0[], g_14108b940[]; extern char *g_14178f670; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_1408aa910 {
    char d[0x28];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    sub_1408aa910();
    void sub_1408ad840(const sub_1408aa910 &);
};
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_1407a9280(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x35b5).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            *(int *)(self + 0x10) |= 0x1;
            sub_1408aa910 *m = *(sub_1408aa910 **)(self + 0x18);
            if (!m) *(sub_1408aa910 **)(self + 0x18) = m = new sub_1408aa910;
            const sub_1408aa910 *s = *(sub_1408aa910 *const *)(&from + 0x18);
            m->sub_1408ad840(s ? *s : **(sub_1408aa910 **)(g_14178f670 + 0x18));
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
