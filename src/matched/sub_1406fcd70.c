typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern "C" void sub_1406fcc50(void *);
extern "C" void sub_1406fb680(void *);
extern "C" void sub_14024d670(void *);
extern "C" void sub_1401203f0(void *);
extern "C" void sub_140175470(void *, u64);
#pragma code_seg(push, ".hlp")
struct B { char x[0x28]; ~B() { sub_1401203f0(this); } };
struct D { char x[0x28]; ~D() { sub_1401203f0(this); } };
struct P : B { D m1; D m2; char t[0x10]; ~P() {} };
#pragma code_seg(pop)
void f(char *o)
{
    if (F(void *, o, 0x20)) {
        sub_1406fcc50(o);
        if (F(u32, o, 0x28) & 0x400) F(void *, o, 0x20) = 0;
        else sub_1406fb680(o + 0x20);
        if (o[0x28] & 2) {
            sub_14024d670(o + 0x18);
            P *p = F(P *, o, 0x98);
            if (p) {
                p->~P();
                sub_140175470(p, 0x88);
            }
        }
    }
}
