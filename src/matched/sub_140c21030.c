typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
u32 sub_140c21030(u32 a){ u32 r=a&1; if(a&2) r|=2; if(a&4) r|=4; if(a&8) r|=8; if(a&0x10) r|=0x100; if(a&0x20) r|=0x400; if(a&0x40) r|=0x800; if(a&0x80) r|=0x20000; return r; }
