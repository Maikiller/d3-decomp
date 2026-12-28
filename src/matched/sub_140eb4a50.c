typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140eb4a50(u8 *p,int i){ p[i>>3] |= 1<<(i&7); }
