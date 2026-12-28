typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u32 sub_140b8c390(u32* a){ u32 m=a[13]; u32 r=a[10]-a[28]; if(r<m) m=r; return m; }
