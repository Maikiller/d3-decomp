char *G(void);
void *f(void){return *(void**)(G()+8);}
