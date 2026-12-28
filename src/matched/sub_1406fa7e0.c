typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
void f(O *o, char *p, void *c, void *s)
{
    if (((int (*)(void *, void *))VF(o, 0x68))(o, s)) {
        int id = sub_1406f9980(o, p);
        int i;
        E *e;
        for (i = 0, e = o->arr; e->p0; e = &o->arr[++i]) {
            int t = sub_140189850(e);
            if (t == -1 || t == id)
                ((void (*)(void *, char *, void *, E *))VF(e->ty, 0xf0))(e->ty, p + e->off, c, e);
        }
    }
}
