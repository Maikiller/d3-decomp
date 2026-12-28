void g(void*); void d(void*,unsigned long long);
void f(void**p){void*q=*p; if(q){g(q); d(q,0x108);}}
