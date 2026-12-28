typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_140584da0(char*p,int a,int b){
#define I(o) *(int*)(p+o)
#define Q(o) *(u64*)(p+o)
I(0xc)=0x3f800000;I(0x20)=0;I(0x28)=0;Q(0x30)=0;Q(0x4c)=0;Q(0x60)=0;Q(0x78)=0;Q(0x10)=0x3f800000;Q(4)=(u64)-1;I(0x1c)=0xbf800000;I(0x2c)=a;I(0x68)=b;Q(0x6c)=(u64)-1;}
