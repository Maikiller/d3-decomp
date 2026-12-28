typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern "C" char *sub_14017dce0(void *);
struct Str { void *d[3]; ~Str() noexcept(false); };
#pragma code_seg(push, ".hlp")
static __forceinline const char *cs(const Str &s) { return sub_14017dce0((char *)&s); }
#pragma code_seg(pop)
extern "C" char *sub_14017dce0(void *);
struct Out { char d[8]; Out(const char *, int); ~Out(); };
struct S { virtual void a(); virtual void b(); virtual void c(); virtual Str name(); Out f(int *p); };
Out S::f(int *p)
{
    int v = *p;
    return Out(cs(name()), v);
}
