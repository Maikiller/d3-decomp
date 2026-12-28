typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
#pragma code_seg(".hlp")
static __inline int p6(int t) { return t == 0x1; }
static __inline int p5(int t) { if (t == 0x25) return 1; return p6(t); }
static __inline int p4(int t) { if (t == 0x2) return 1; return p5(t); }
static __inline int p3(int t) { if (t == 0x4) return 1; return p4(t); }
static __inline int p2(int t) { if (t == 0x3) return 1; return p3(t); }
static __inline int p1(int t) { if (t == 0x16) return 1; return p2(t); }
#pragma code_seg()
int sub_14050eaf0(void *self, int t) { if (t == 0x22) return 1; return p1(t); }
