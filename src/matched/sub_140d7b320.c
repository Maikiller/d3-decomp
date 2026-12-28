typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long i64;
void sub_140d7b320(u8* p,u32* a){ u32 t=a[1]; u32 v=a[0]; if(t-1<=1){ if(v) v=t; p[0x1f0]&=~(u8)t; p[0x1f0]|=(u8)v; } else if(p[0x315]) *(u32*)(p+0x18)=0x86; }
