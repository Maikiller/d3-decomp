typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
u32 sub_140ac0140(u32 *p){ u32 h = *p; h ^= *p << 3; h += h >> 5; h ^= h << 4; h += h >> 17; h ^= h << 25; h += h >> 6; *p = h; return h; }
