char g(void*,void*,int*); char f(void*a,void*b,int c){int t=c; return g(a,b,&t)&&t==c;}
