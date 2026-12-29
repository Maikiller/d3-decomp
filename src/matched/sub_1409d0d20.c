struct LogMessage {
    char d[0x40];
    LogMessage(int, const char *, int);
    ~LogMessage();
    LogMessage &operator<<(const char *);
};
struct LogFinisher { void operator=(LogMessage &); };
extern "C" void sub_140af7270(void *, const void *);
extern "C" char g_14113e450[];
struct M {
    char p[8]; __int64 u; unsigned has; unsigned pad; bool a; bool b;
    void merge(const M &from);
    bool h0() const { return (has & 0x1u) != 0; }
    bool h1() const { return (has & 0x2u) != 0; }
    bool ga() const { return a; }
    bool gb() const { return b; }
    void sa(bool x) { has |= 0x1u; a = x; }
    void sb(bool x) { has |= 0x2u; b = x; }
};
void M::merge(const M &from)
{
    !(&from == this) ? (void)0 : LogFinisher() = LogMessage(3, g_14113e450, 0x19e1) << "CHECK failed: (&from) != (this): ";
    if (from.has & (0xffu << (0 % 32))) {
        if (from.h0()) sa(from.ga());
        if (from.h1()) sb(from.gb());
    }
    sub_140af7270(&u, &from.u);
}
extern "C" void sub_1409d0d20(M *a, const M *b) { a->merge(*b); }
