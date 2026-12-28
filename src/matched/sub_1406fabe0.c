typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
struct V { virtual void v0(); virtual void v1(); virtual int size(); };
void f(void *a, char *p, char *d, char *s, int a5)
{
    void *t = F(void *, d, 0x38);
    int s1 = ((V *)t)->size();
    int s2 = ((V *)t)->size();
    *(int *)(s + s1) = *(int *)(p + s2);
    a5 += 4;
    ((void (*)(void *, char *, char *, char *, int))VF(t, 0xe8))(t, p, d, s, a5);
}
