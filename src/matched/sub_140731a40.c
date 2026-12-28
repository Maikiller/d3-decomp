typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
struct Str { char d[0x20]; Str(const char *); ~Str(); };
extern "C" char *sub_14017dce0(void *);
extern "C" const char *sub_140ebdc30(const char *);
struct O { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(void *, void *, const Str &); };
typedef void (*Fn)(void *, void *, void *, Str *);
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
int f(O *o, char *d, void *s, void *a)
{
    Fn fn = (Fn)VF(o, 0x20);
    Str t(sub_140ebdc30(sub_14017dce0(s)));
    fn(o, F(void *, d, 0x20), a, &t);
    return 1;
}
