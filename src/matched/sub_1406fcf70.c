typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct S { u32 h; u32 next; u32 gen; char r[0xc]; } S;
extern int sub_140700130(void *);
extern void sub_140175490(void *, int);
int f(char *o)
{
    u32 idx;
    S *s;
    u32 gen, m;
    if (!F(int, o, 0x114)) {
        if (!F(int, o, 0x118) || !sub_140700130(o)) return -1;
    }
    idx = F(u32, o, 0x110);
    s = &F(S *, o, 0x120)[idx];
    F(u32, o, 0x110) = s->next;
    gen = s->gen;
    sub_140175490(s, 0x18);
    F(int, o, 0x114)--;
    s->h = (gen << 18) | (idx & 0x3ffff);
    F(int, o, 0x10c)++;
    m = F(u32, o, 0x108);
    if (m == 0x3ffff || m < idx) F(u32, o, 0x108) = idx;
    return s->h;
}
