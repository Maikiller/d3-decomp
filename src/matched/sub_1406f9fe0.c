typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
extern void sub_1401896a0(E *); extern void sub_140189860(E *, void *); extern void sub_140189640(E *, void *, int);
void f(void *o, char *p, char *d, void *s, void *a5)
{
    if (((int (*)(void *, void *))VF(o, 0x60))(o, d)) {
        E tmp;
        sub_1401896a0(&tmp);
        sub_140189860(&tmp, d);
        ((void (*)(void *, char *, E *, void *, void *))VF(tmp.ty, 0x90))(tmp.ty, p, &tmp, s, a5);
    }
}
