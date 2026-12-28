typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u32* sub_140b810e0(u32* a, u32* b, u32* c){ if(*a<*b){ if(*b<*c) return b; if(*a<*c) return c; return a; } if(*a<*c) return a; return *b<*c?c:b; }
