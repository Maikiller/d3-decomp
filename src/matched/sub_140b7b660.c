typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u64 sub_140b7b660(u8* s, u64 n){ u8* p; u8* e=s+n; for(p=s;p!=e;p++){ u8 c=*p; if(c!=' ' && (u8)(c-9)>4) break; } return p-s; }
