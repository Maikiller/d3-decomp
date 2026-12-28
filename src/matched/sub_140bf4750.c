typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
u32 sub_140bf4750(u8* p, u8 d){ u32 x=p[0]^p[1]^p[2]^p[3]^p[4]^p[5]^p[6]^p[7]^p[8]; return (((x>>4)^x)+d)&0xf; }
