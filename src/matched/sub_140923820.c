typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 start; u64 pad; u8 done; } T;
typedef struct { u8 p[4]; float limit; u8 q[5]; u8 on; } C;
void sub_140923820(T *t, u64 now, C *c)
{
    if (!t->done && c->on)
        t->done = (float)(now - t->start) > c->limit;
}
