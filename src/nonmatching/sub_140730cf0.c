typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct K { int k; int v; } K;
typedef void (*Fn)(K *, u32, void *);
void f(void *o, int *p, char *d, Fn fn, void *a5)
{
    int v = *p;
    int k = ((int (*)(void *, void *, int *))VF(o, 0x140))(o, d, p);
    if (k != -1) {
        u32 fl = F(u32, d, 0x30);
        u32 m = ~(fl >> 8) & 1;
        K key;
        key.k = k;
        key.v = v;
        if (fl & 0x4200) m |= 2;
        if (fl & 0x800) m |= 0x10;
        if (fl & 0x700000) m |= 8;
        fn(&key, m, a5);
    }
}
