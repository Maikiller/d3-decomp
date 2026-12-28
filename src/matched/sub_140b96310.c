typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct { u64 a,b; u32 c; u32 pad; } E;
void sub_140b96310(E* p, u32 n){ E* e=p+n; for(;p<e;p++){ p->a=0; p->b=0; p->c=0; } }
