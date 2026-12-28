extern void*V[]; void d(void*,unsigned long long);
void*f(void**p,unsigned char fl){p[0]=V; if(fl&1) d(p,16); return p;}
