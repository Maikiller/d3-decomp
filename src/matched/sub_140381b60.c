void *G(void);
void f(char*p){*(void**)(p+0x1268)=G();}
