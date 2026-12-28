typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
struct E { void *p0; void *ty; char rest[0xb0]; };
extern "C" void sub_140189640(E *, void *, int);
extern "C" void *sub_1408c70f0(int);
extern "C" void sub_1401e7530(void *, int, int);
extern "C" void sub_1402533f0(void *);
#pragma code_seg(push, ".hlp")
struct S { char d[0x78]; int flag; S(int a, int b) { sub_1401e7530(this, a, b); } ~S() { sub_1402533f0(this); } };
struct P { u64 z; void *r; int a; void *p4; S *s; };
#pragma code_seg(pop)
void f(char *o, char *r, int a, void *p4)
{
    void *t = sub_1408c70f0(F(int, o, 0x50));
    E tmp;
    sub_140189640(&tmp, t, 0);
    S s(0x10, 0);
    s.flag = 1;
    P p;
    p.z = 0; p.r = r; p.a = a; p.p4 = p4; p.s = &s;
    ((void (*)(void *, char *, P *, E *))VF(t, 0xf0))(t, r, &p, &tmp);
    F(volatile u32, r, 8) |= 4;
}
