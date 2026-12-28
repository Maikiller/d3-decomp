typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u8 sub_140b9e5f0(u32* a, u32* b){ if(a[0]<b[0]) return 1; if(a[0]==b[0]){ if(a[1]<b[1]) return 1; if(a[1]==b[1]) return a[2]<b[2]; } return 0; }
