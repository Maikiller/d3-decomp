typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void sub_140935860(void*); void del(void*,u64);
void* f(void*p,unsigned fl){ sub_140935860(p); if(fl&1) del(p,32); return p; }
