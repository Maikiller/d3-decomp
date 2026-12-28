typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
extern "C" void *sub_140113ee0(void *);
extern "C" void sub_1401945a0(void *);
extern "C" void sub_140173530(void *);
extern "C" void sub_14017fa50(void *, int);
extern "C" void sub_140172f30(void *);
extern "C" void sub_1401756f0(void *, void *);
#pragma code_seg(push, ".hlp")
struct K { char x[0x28]; ~K() { sub_140172f30(this); } };
struct H { void *p; ~H() { p = 0; } };
struct M { H h; char pad[8]; K k; ~M() { sub_14017fa50(this, 0); } };
struct N { char x[8]; ~N() { sub_140173530(this); } };
struct P { char a[0x10]; M m; N n; ~P() { sub_1401945a0(this); } };
#pragma code_seg(pop)
void f(P *p)
{
    void *x = sub_140113ee0(p);
    if (p) {
        p->~P();
        sub_1401756f0(p, x);
    }
}
