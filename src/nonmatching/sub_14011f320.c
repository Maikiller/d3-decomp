void g(void); void h(void*,void*,int*);
char f(void){g(); return 1;}
void f2(void*a,void*b,int c){int t=c; h(a,b,&t);}
