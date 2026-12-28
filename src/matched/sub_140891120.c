struct sub_140ad10f0 {
    char d[0x40];
    sub_140ad10f0(int, const char *, int);
    ~sub_140ad10f0() { sub_1402ae450(); }
    void sub_1402ae450();
};
extern "C" {
extern char g_1410d7c90, g_14108b940;
sub_140ad10f0 &sub_140ad1360(sub_140ad10f0 &, const char *);
void sub_140ad1230(void *, sub_140ad10f0 &);
void sub_140af7270(void *, void *);
}
struct Fin { void operator=(sub_140ad10f0 &m) { sub_140ad1230(this, m); } };
inline bool hb(const char *m, int i) { return (*(const unsigned *)(m + 0x10) & (1u << i)) != 0; }
extern "C" void sub_140891120(char *self, char *from)
{
    !(from == self) ? (void)0 : Fin() = sub_140ad1360(sub_140ad10f0(3, &g_1410d7c90, 0x209a), "CHECK failed: (&from) != (this): ");
    if (*(unsigned *)(from + 0x10) & 0xff) {
        if (hb(from, 0)) {
            __int64 v = *(__int64 *)(from + 0x18);
            *(unsigned *)(self + 0x10) |= 1;
            *(__int64 *)(self + 0x18) = v;
        }
        if (hb(from, 1)) {
            int v = *(int *)(from + 0x20);
            *(unsigned *)(self + 0x10) |= 2;
            *(int *)(self + 0x20) = v;
        }
    }
    sub_140af7270(self + 0x8, from + 0x8);
}
