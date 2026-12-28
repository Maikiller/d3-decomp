typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
#include <intrin.h>
void sub_140b726f0(__int64 volatile *d, __int64 *s, int o)
{
    __int64 v = *s;
    if (o != 5) {
        if (o != 0) _ReadWriteBarrier();
        *d = v;
    } else _InterlockedExchange64(d, v);
}
