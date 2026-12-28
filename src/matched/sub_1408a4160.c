typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
void sub_1408a4160(char*a,u64*b,int*c){ *(u64*)a=1; *(int*)(a+0x20)=c[0]; *(int*)(a+0x24)=c[1]; *(u64*)(a+0x28)=*b; *(u64*)(a+0x18)=*b; *(int*)(a+0x10)=c[0]; *(int*)(a+0x14)=c[1]; *(u64*)(a+8)=0x3f800000; }
