typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_1403c79d0(char *o) { D(o,0) = -1; Q(o,8) = 0; Q(o,0x10) = 0; Q(o,0x18) = 0; Q(o,0x24) = 0; Q(o,0x2c) = 0; Q(o,0x34) = 0; D(o,0x20) = -1; *(volatile int*)(o+0x3c) = -1; *(volatile float*)(o+0x44) = -1.0f; *(volatile int*)(o+0x40) = 0; *(volatile int*)(o+0x48) = -1; *(volatile float*)(o+0x50) = -1.0f; *(volatile int*)(o+0x4c) = 0; *(volatile int*)(o+0x54) = -1; }
