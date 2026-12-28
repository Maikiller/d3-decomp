typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
void f(void *o, char *p, void *c, void *s, int a5, int a6)
{
    int id = sub_1406f9980(o, p);
    int i = 0;
    E *e = sub_140188d10(o, 0);
    while (e->p0) {
        int t = sub_140189850(e);
        if (t == -1 || t == id)
            ((void (*)(void *, char *, E *, void *, int, int))VF(e->ty, 0xe8))(e->ty, p + e->off, e, s, e->off + a5, a6);
        e = sub_140188d10(o, ++i);
    }
}
