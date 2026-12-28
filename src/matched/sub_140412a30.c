/* 0x140412a30 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
#pragma code_seg(".aux")
static __forceinline int base(int x) { if (x == 2) return 1; if (x == 0x25) return 1; return x == 1; }
#pragma code_seg()
int sub_140412a30(void *t, int x) { if (x == 11) return 1; return base(x); }
