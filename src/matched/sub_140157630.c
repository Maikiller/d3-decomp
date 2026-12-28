typedef unsigned char u8;
u8 g(void*);
u8 f(void *p){ if(!p) return 0; return g(p); }
