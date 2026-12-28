typedef void (*FN)(void*);
void f(void*x,void**pp){void*o=*pp; if(o){(*(FN*)(*(char**)o+0x10))(o); *pp=0;} else *pp=0;}
