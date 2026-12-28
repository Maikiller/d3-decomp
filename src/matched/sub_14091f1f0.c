typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void *(*F)(u64, u64*, u64, u64);
void *sub_14091f1f0(F fn, u64 *a, u64 *b, u64 *c, u64 *d){ return fn(*a, b, *c, *d); }
