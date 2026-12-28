typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
__int64 _InterlockedCompareExchange64(__int64 volatile *, __int64, __int64);
#pragma intrinsic(_InterlockedCompareExchange64)
i64 sub_140b1d850(i64 volatile *d, i64 c, i64 x)
{
    return _InterlockedCompareExchange64(d, x, c);
}
