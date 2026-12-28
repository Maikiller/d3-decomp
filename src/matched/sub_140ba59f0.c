typedef unsigned __int64 u64;
void d(void*);
void fr(void*,u64);
void *f(void *s, unsigned int flags){ d(s); if(flags&1) fr(s,0x180); return s; }
