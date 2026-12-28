typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140b7c710(char* a){ u64** n=(u64**)(a+8); *F(u64**,a,0x10)=F(u64*,a,8); ((u64**)n[0])[1]=n[1]; n[1]=(u64*)n; n[0]=(u64*)n; }
