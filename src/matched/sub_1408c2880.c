typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
void sub_1408c2880(char*a,char*e){ for(;a!=e;a+=0x20){ char* volatile h=a; *(u64*)a=8; *(u64*)(a+0x10)=0; *(u64*)(a+8)=0; *(int*)(a+0x18)=0x3f800000; } }
