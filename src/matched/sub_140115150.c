void*g1(void*); void g2(void*,void*,int);
void f(void*p,int n){g2(p,g1(p),n);}
