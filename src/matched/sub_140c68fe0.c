typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
u32 sub_140c68fe0(u8*p,int i){ p+=i; int x=(p[1]<<8)|p[2]; return ((u32)p[0]<<24)|(x<<8)|p[3]; }
