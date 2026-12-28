typedef void (*FN)(void*,int);
void f(void*x,void*o,int c){(*(FN*)(*(char**)o+0xa0))(o,c);}
