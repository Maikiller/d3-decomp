typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
struct Obj { u32 b0 : 1; u32 b1 : 1; u32 ref : 25; };
extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
extern "C" void sub_14072fc20(void *);
extern "C" char *sub_140730290();
extern "C" void sub_14072e940(void *, void *);
extern "C" char g_141708940[];
#pragma code_seg(push, ".hlp")
struct Lock { void *c; Lock(void *x) : c(x) { sub_1401204a0(c); } ~Lock() { sub_1401204b0(c); } };
#pragma code_seg(pop)
void f(Obj **h)
{
    if (*h) {
        Lock l(g_141708940);
        (*h)->ref--;
        if (!((*h)->ref > 0)) {
            (*h)->b0 = 0;
            sub_14072fc20(*h);
            sub_14072e940(sub_140730290() + 0x30, *h);
            *h = 0;
        }
    }
}
