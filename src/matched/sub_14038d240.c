typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
void sub_14038d240(char* p, int v) { *(u32*)(p+0x4c)&=~4u; *(int*)(p+0x250)=v; *(int*)(p+0x254)=0; }
