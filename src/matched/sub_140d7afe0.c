typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long i64;
void sub_140d7afe0(u8* p,u16* r){ u16 e=r[2]; u16 n=*(u16*)(p+0x104); u16 s=r[0]; if(e<n && s<n){ for(;s<=e;s++) (*(u8**)(p+0x120))[s]&=0xfe; } else if(p[0x315]) *(u32*)(p+0x18)=0x86; }
