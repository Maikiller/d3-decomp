/* 0x1403bede0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
#pragma code_seg(".aux")
static __forceinline int base(int x) { if (x == 2) return 1; if (x == 0x25) return 1; return x == 1; }
#pragma code_seg()
int sub_1403bede0(void *t, int x) { if (x == 21) return 1; return base(x); }
