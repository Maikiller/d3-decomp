typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#pragma code_seg(".aux")
static __forceinline int l2(int t) { if (t == 0x25) return 1; return t == 1; }
static __forceinline int l1(int t) { if (t == 2) return 1; return l2(t); }
#pragma code_seg()
int sub_140268dc0(void *s, int t) { if (t == 0x14) return 1; return l1(t); }
