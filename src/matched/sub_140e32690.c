typedef unsigned __int64 u64;
extern char g_vt[];
void fr(void*,u64);
void *f(void **s, unsigned int flags){ s[0]=g_vt; if(flags&1) fr(s,0x18); return s; }
