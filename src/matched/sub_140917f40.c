typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
u8 sub_140917f40(u8 *a, u8 *b){ if (a && b && *(u64*)(a+0x10) && *(u64*)(b+8)) return 1; return 0; }
