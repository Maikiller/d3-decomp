typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140b7f290(void* u, char* e){ u64** n; e+=0x18; n=(u64**)e; *F(u64**,e,8)=n[0]; ((u64**)n[0])[1]=n[1]; n[1]=(u64*)n; n[0]=(u64*)n; }
