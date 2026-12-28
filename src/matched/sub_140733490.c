typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct Str { u64 d[3]; Str(); Str(const char*); ~Str(); const char *c_str(); const char *format(const char*, ...); };
struct R { char d[0x20]; R(const char*, int); R(const R&); ~R(); };
const char *sub_140780fd0(int);
struct K { R f(int*); };
R K::f(int *p)
{
    int v = *p;
    Str t(sub_140780fd0(v));
    return R(t.c_str(), v);
}
