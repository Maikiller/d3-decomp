typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_140b882a0(char* t, u64* k, u32 h){ int i; if(!F(int*,t,0)) return -1; for(i=F(int*,t,0)[h];i!=-1;i=F(int*,t,0x10)[(u32)i]){ char* e=F(char*,t,8)+(u64)(u32)i*8; if(F(u32,e,0)==*(u32*)k) break; } return i; }
