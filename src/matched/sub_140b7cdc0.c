typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct { int i; int* slot; } It;
It* sub_140b7cdc0(char* t, It* out, u64* key){ u64 k=*key; u64 h=k; int* s; int i;
 h^=h>>33; h*=0xff51afd7ed558ccdULL; h^=h>>33; h*=0xc4ceb9fe1a85ec53ULL;
 s=F(int*,t,0)+(((h>>33)^(u32)h)&(F(u32,t,0x20)-1));
 for(i=*s;i!=-1;i=*s){ if(F(u64*,t,8)[(u64)(u32)i*2]==k) break; s=F(int*,t,0x10)+(u32)i; }
 out->i=i; out->slot=s; return out; }
