typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140eb4a70(u8 *p,int i){ return (p[i>>3]>>(i&7))&1; }
