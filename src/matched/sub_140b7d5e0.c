typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef void (*FN)(void*,void*,void*);
u64* sub_140b7d5e0(u64* a, u64 v){ a[0]=v; a[1]=0; a[2]=0; a[3]=0; a[4]=0; return a; }
void sub_140b7d5e0_b(u64* a, void* x){ FN f=(FN)a[1]; if(f) f((void*)a[2],(void*)a[0],x); }
void sub_140b7d5e0_c(u64* a, void* x){ FN f=(FN)a[3]; if(f) f((void*)a[4],(void*)a[0],x); }
