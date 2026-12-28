typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140b80280(u64* h, char* e){ u64** n=(u64**)(e+0x10); u64* o=(u64*)h[0]; *(u64**)n[1]=n[0]; ((u64**)n[0])[1]=n[1]; n[1]=(u64*)F(u64*,o,8); n[0]=o; F(u64**,o,8)=n; *(u64***)n[1]=n; }
