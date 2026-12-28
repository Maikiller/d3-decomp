typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct { u32 k, v; } P;
void sub_140b81060(P* f, P* l){ P* i; for(i=f+1;i!=l;i++){ P v=*i; P* h=i; while(h!=f && v.k<h[-1].k){ *h=h[-1]; h--; } *h=v; } }
