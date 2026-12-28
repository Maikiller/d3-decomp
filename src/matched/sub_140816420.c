struct LogMessage {
    char d[0x40];
    LogMessage(int, const char *, int);
    ~LogMessage();
    LogMessage &operator<<(const char *);
};
struct LogFinisher { void operator=(LogMessage &); };
extern "C" void sub_140af7270(void *, const void *);
extern "C" char g_1410c12b0[];
struct M {
    char p[8]; __int64 u; unsigned has; unsigned pad; int v;
    void merge(const M &from);
    bool has_v() const { return (has & 0x1u) != 0; }
    int get_v() const { return v; }
    void set_v(int x) { has |= 0x1u; v = x; }
};
void M::merge(const M &from)
{
    !(&from == this) ? (void)0 : LogFinisher() = LogMessage(3, g_1410c12b0, 0x41ef) << "CHECK failed: (&from) != (this): ";
    if (from.has & (0xffu << (0 % 32))) {
        if (from.has_v()) set_v(from.get_v());
    }
    sub_140af7270(&u, &from.u);
}
extern "C" void sub_140816420(M *a, const M *b) { a->merge(*b); }
