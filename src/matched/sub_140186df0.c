typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct Str { u64 d[3]; Str(); Str(const char*); ~Str(); const char *c_str(); const char *format(const char*, ...); };
struct K { Str f(i64 *v); };
Str K::f(i64 *v)
{
    return Str(Str().format("%lld", *v));
}
