typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
extern char *sub_140189840(void *, void *);
void f(char *o, char *e, void *c, u32 r, int *a5, u64 *a6)
{
    char *x = sub_140189840(e, o);
    *a5 = 0;
    *a6 = 0;
    if (e[0x30] & 2) {
        *a5 = F(int, o, 8);
        *a6 = F(u64, o, 0);
    } else {
        u64 v = F(u64, o, 0);
        *a6 = v;
        if (v)
            *a5 = F(u32, x, 4) / r;
    }
}
