void G(void*);
void D(void*, unsigned __int64);
void* f(void*p, unsigned x){ G(p); if(x&1) D(p,0x3098); return p; }
