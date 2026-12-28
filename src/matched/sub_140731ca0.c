typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct Str { u64 d[3]; Str(); Str(const char*); ~Str(); const char *c_str(); const char *format(const char*, ...); };
struct R { char d[0x20]; R(const char*, float); R(const R&); ~R(); };
struct C { virtual void v0(); virtual void v1(); virtual void v2(); virtual Str get(); R f(float *p); };
R C::f(float *p)
{
    float v = *p * 0.017453292f;
    Str t = get();
    return R(t.c_str(), v);
}
