struct LogMessage {
    char d[0x40];
    LogMessage(int, const char *, int);
    ~LogMessage();
    LogMessage &operator<<(const char *);
};
struct LogFinisher { void operator=(LogMessage &); };
extern "C" void sub_140af7270(void *, const void *);
extern "C" char g_1410b49a0[];
struct M {
    char p[8]; __int64 u; unsigned has; unsigned pad; __int64 a; int b; int c;
    void merge(const M &from);
    bool h0() const { return (has & 0x1u) != 0; }
    bool h1() const { return (has & 0x2u) != 0; }
    bool h2() const { return (has & 0x4u) != 0; }
    __int64 ga() const { return a; }
    int gb() const { return b; }
    int gc() const { return c; }
    void sa(__int64 x) { has |= 0x1u; a = x; }
    void sb(int x) { has |= 0x2u; b = x; }
    void sc(int x) { has |= 0x4u; c = x; }
};
void M::merge(const M &from)
{
    !(&from == this) ? (void)0 : LogFinisher() = LogMessage(3, g_1410b49a0, 0x7e65) << "CHECK failed: (&from) != (this): ";
    if (from.has & (0xffu << (0 % 32))) {
        if (from.h0()) sa(from.ga());
        if (from.h1()) sb(from.gb());
        if (from.h2()) sc(from.gc());
    }
    sub_140af7270(&u, &from.u);
}
extern "C" void sub_14079fa40(M *a, const M *b) { a->merge(*b); }
