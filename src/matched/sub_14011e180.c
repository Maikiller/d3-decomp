char g(void*,void*,void*,int*,int);
char f(void*a,void*b,void*c,int d,int e){int t=d; return g(a,b,c,&t,e)&&t==d;}
