typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u8 sub_140b8de10(u8 a, u8 b){ if(a==0xb||b==0xb) return 0xb; if(a==0xa||b==0xa) return 0xa; if(a==0x11||b==0x11) return 0x11; if(a==0xd||b==0xd) return 0xd; if(a==0x17||b==0x17) return 0x17; if(a==1||b==1) return 1; if(a==2||b==2) return 2; return b; }
