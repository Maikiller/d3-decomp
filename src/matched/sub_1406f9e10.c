typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
extern void *g_1413fc718, *g_141400890;
extern void sub_140733fb0(void *, void *, void *);
extern void sub_1407d3750(void *, void *, void *);
static __forceinline E *nx(void *o, int *i) { int k = *i; *i = k + 1; return sub_140188d10(o, k); }
void f(void *o, char *p, void *c, void *s, void *a5)
{
    if (((int (*)(void *, void *))VF(o, 0x60))(o, c)) {
        if (o == g_1413fc718) sub_140733fb0(p, s, a5);
        else if (o == g_141400890) sub_1407d3750(p, s, a5);
        else {
            int i = 0;
            E *e;
            while ((e = nx(o, &i))->p0) {
                ((void (*)(void *, char *, E *, void *, void *))VF(e->ty, 0x90))(e->ty, p + e->off, e, s, a5);
            }
        }
    }
}
