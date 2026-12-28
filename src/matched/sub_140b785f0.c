typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140b785f0(char* a){ u32 i; if(F(int*,a,0)){ for(i=0;i<F(u32,a,0x20);i++) F(int*,a,0)[i]=-1; } F(u32,a,0x24)=0; }
