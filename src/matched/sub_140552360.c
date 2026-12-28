typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef u64 (*FN)(u64,u64,u64,u64); u64 sub_140552360(FN fn,u64*a,u64*b,u64*c,u64 d){return fn(*a,*b,*c,d);}
