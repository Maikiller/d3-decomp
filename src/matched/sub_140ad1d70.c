typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
u32 sub_140ad1d70(u32 x){ u32 r; r = (u8)x; r <<= 8; r |= (u8)(x >> 8); r <<= 8; r |= (u8)(x >> 16); r <<= 8; r |= x >> 24; return r; }
