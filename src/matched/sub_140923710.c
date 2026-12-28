typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
i64 sub_140923710(u8 *t, u8 *v){ u8 *old = *(u8**)(t+8); *(u8**)(t+8) = v; return v - old; }
