typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; int off; char pad[0x1c]; u32 fl; char rest[0x8c]; } E;
typedef struct O { char p[0x18]; E *arr; } O;
extern int sub_1406f9980(void *, void *);
extern E *sub_140188d10(void *, int);
extern int sub_140189850(E *);
extern u32 sub_140189c10(void *);
struct V { virtual void a(); virtual void b(); virtual int size(); };
void f(void *a, char *p, char *d, void *s)
{
    void *t = F(void *, d, 0x38);
    int b = sub_140189c10(s) & 1;
    { int o = ((V *)t)->size(); F(int, p, o) = b; }
    if (b)
        ((void (*)(void *, char *, char *, void *))VF(t, 0x110))(t, p, d, s);
}
