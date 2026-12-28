void g(void*,void*,void*,int,int);
void f(char*s,void*b,void*c){g(*(void**)(*(char**)(s+8)+8),b,c,0,0);}
