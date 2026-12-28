typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void *sub_14017dce0(void*); int sub_1406deb80(int, void*);
struct C { virtual void v00(); };
void sub_140730a30(void **a, void *b, int *c, void *d)
{
    void *t = sub_14017dce0(d);
    int r = ((int(*)(void*,void*,int*))(((void**)*a)[0x140/8]))(a, b, c);
    *c = sub_1406deb80(r, t);
}
