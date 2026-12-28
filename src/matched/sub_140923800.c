typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
i64 sub_140923800(void *a, u8 *v, u8 **p){ u8 *old = *p; *p = v; return old ? v - old : 0; }
