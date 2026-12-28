typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
struct Str { char d[0x20]; Str(const char *); ~Str(); };
extern "C" char *sub_14017dce0(void *);
extern "C" void sub_14017dbf0(void *, const char *);
extern "C" const char *sub_140ebdd30(const char *);
extern "C" const char g_140fc6ead[];
extern "C" void *g_1413e0398;
extern Str sub_140745340(int, int, int);
void f(void *a, char *d, int *v, void *out)
{
    int x = *v;
    if (x != -1) {
        int k = F(int, F(char *, d, 0x20), 0x50);
        if (k != 0x2f)
            sub_14017dbf0(out, sub_140ebdd30(sub_14017dce0(&sub_140745340(x, k, 1))));
        else
            ((void (*)(void *))VF(g_1413e0398, 0x28))(g_1413e0398);
    } else
        sub_14017dbf0(out, g_140fc6ead);
}
