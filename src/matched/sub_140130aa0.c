typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
extern void* v1[]; void del(void*,u64);
void* f(void**p,unsigned fl){ *p=v1; if(fl&1) del(p,104); return p; }
