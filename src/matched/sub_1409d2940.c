typedef unsigned __int64 u64;
extern "C" { extern char g_14113e450[], g_14108b940[]; extern char *g_14180aec8; void sub_140af7270(void *, const void *); void *sub_140175460(u64); void sub_14017b950(void *, const void *, u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
extern "C" void sub_140608ca0(void *, const void *);
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct Str {
    char *ptr; u64 size; u64 cap : 63; u64 local : 1; char buf[0x10];
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
    Str() : size(0) { ptr = buf; cap = 0xf; local = 1; buf[0] = 0; }
};
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_1409d2940(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_14113e450, 0x10ac).sub_140ad1360(g_14108b940));
    { char *to = self + 0x20; sub_140608ca0(to, &from + 0x20); }
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            const Str &s = **(const Str *const *)(&from + 0x18);
            *(int *)(self + 0x10) |= 0x1;
            Str *d = *(Str **)(self + 0x18);
            if (d == (Str *)g_14180aec8) {
                d = new Str;
                *(Str **)(self + 0x18) = d;
            }
            if (d != &s) sub_14017b950(d, s.ptr, s.size);
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
