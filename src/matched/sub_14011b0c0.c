void g(void*); void d(void*,unsigned long long);
void f(void**p){if(p){g(p[1]); p[1]=0; d(p,0x10);}}
