typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
u8 sub_14061fdd0(char*c,int d,u8 e){ u32 v=*(u32*)(c+0x804); if(e) return v==(1<<d); return (v>>d)&1; }
