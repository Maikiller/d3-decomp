extern void*D; void g(void*); void d(void*,unsigned long long);
void f(void){void*p=D; D=0; if(p){g(p); d(p,8);}}
