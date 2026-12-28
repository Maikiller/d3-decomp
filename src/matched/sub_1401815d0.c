typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char pad[0x18]; u64 size; } S;
int sub_1401815d0(void *self, S *p, __int64 n, u64 al)
{
    __int64 h = (__int64)p + 0x20;
    __int64 u = (al - 1 + h) & (0 - al);
    __int64 r = (p->size >> 1) - u - n + h;
    return r < 0x7fffffff ? (int)r : 0x7fffffff;
}
