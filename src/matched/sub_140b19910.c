typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u8 sub_140b19910(char* a, char** out, int* n){ int pos=F(int,a,0x18); int len=F(int,a,0x10); if(pos<len){ int c=F(volatile int,a,0x14); { int r=len-pos; c = r<c ? r : c; } F(int,a,0x1c)=c; *out=F(char*,a,8)+pos; *n=F(int,a,0x1c); F(int,a,0x18)+=F(int,a,0x1c); return 1; } F(int,a,0x1c)=0; return 0; }
