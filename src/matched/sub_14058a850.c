void g(void*); void d(void*,unsigned long long);
void*f(void*p,unsigned fl){g(p); if(fl&1) d(p,0x3098); return p;}
