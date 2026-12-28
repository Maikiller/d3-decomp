typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
u32 sub_14037f790(char* p) { u32 i; u64 n=*(u64*)(p+0x118); for(i=0;i<n;i++) if((*(u64**)(p+0x110))[i]==0) return i; return 0xffffffff; }
