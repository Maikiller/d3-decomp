typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
extern "C" char g_140fc8178[];
struct Tmp {
    char *p;
    u64 size;
    u64 cap : 63;
    u64 local : 1;
    char buf[0x10];
    ~Tmp() { if (!local) sub_140175be0(p); }
};
struct Res { char d[0x28]; ~Res(); };
Tmp sub_140b1d3a0(const void *);
Res sub_140ad2c40(const char *, const Tmp &, const char *);
struct Obj { Res sub_140ad83d0(const void *a); };
Res Obj::sub_140ad83d0(const void *a)
{
    return sub_140ad2c40(g_140fc8178, sub_140b1d3a0(a), g_140fc8178);
}
