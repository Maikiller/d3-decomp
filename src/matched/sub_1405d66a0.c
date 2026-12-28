typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
void sub_1405d66a0(char*c,char*d,char*e){ *(int*)c=*(int*)(d+0x14); *(int*)(c+4)=*(int*)(d+0xc); *(int*)(c+8)=*(int*)(d+0x4ca4); *(int*)(c+0xc)=*(int*)(d+0x4cac);
 *(u32*)(c+0x10)=(*(u32*)(e+0xc)>>2)&1; *(int*)(c+0x14)=*(int*)(d+0x5c48); *(char**)(c+0x18)=e+0x58; *(char**)(c+0x20)=e+0xb8; *(char**)(c+0x28)=d+0xc7c; *(char**)(c+0x30)=d+0x7c; }
