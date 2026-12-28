void D(void*);
void Z(void*, unsigned __int64);
void* f(void* p, unsigned int fl){ D(p); if (fl & 1) Z(p, 0x268); return p; }
