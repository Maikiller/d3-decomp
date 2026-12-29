typedef unsigned __int64 u64;
extern "C" void *memcpy(void *, const void *, u64);
extern "C" void sub_140176e10(void *, u64);
extern "C" const char g_14115ea78[];
struct Str {
    char *p; u64 n; u64 cap : 63; u64 flag : 1; char buf[16];
    Str() : n(0) { p = buf; cap = 15; flag = 1; buf[0] = 0; }
    ~Str();
    void assign(const char *s, u64 len) { sub_140176e10(this, len); memcpy(p, s, len); p[len] = 0; n = len; }
    Str(const char *s, u64 len) : Str() { assign(s, len); }
};
struct C { Str sub_140aa1340(); };
Str C::sub_140aa1340() { return Str(g_14115ea78, 0x27); }
