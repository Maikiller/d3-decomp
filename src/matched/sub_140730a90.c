typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
struct Str { char d[0x20]; Str(const char *); ~Str(); };
extern "C" char *sub_14017dce0(void *);
extern "C" void sub_14017dbf0(void *, const char *);
extern "C" const char *sub_140ebdd30(const char *);
extern "C" const char g_140fc6ead[];
extern "C" const char *g_1413f87c8;
extern Str sub_1406e1270(int, int, int);
void f(void *o, char *d, int *v, void *out)
{
    int x = *v;
    if (x != -1) {
        if (x != -2) {
            int k = ((int (*)(void *, void *))VF(o, 0x140))(o, F(void *, d, 0x20));
            sub_14017dbf0(out, sub_140ebdd30(sub_14017dce0(&sub_1406e1270(k, *v, 1))));
        } else
            sub_14017dbf0(out, g_1413f87c8);
    } else
        sub_14017dbf0(out, g_140fc6ead);
}
