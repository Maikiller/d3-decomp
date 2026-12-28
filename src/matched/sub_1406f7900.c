typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct E; struct H { virtual void v00(); };
struct E { void *a; void **b; };
void sub_1401888e0(void*); E *sub_140188d10(void*, int);
void sub_1406f7900(void *o, void *b, void *x)
{
    E *p; int i;
    sub_1401888e0(o);
    for (i = 0, p = sub_140188d10(o, i); p->a; p = sub_140188d10(o, ++i))
        ((void(*)(void*,E*,void*))(((void**)*p->b)[0x120/8]))(p->b, p, x);
}
