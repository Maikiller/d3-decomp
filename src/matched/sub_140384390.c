void *G(void);
int f(char*p){return *(void**)(p+0x1268)==G();}
