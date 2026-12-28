extern char g1;
extern int F(void*);
extern char* G(void*);
extern void H(void*,void*);
void f(void* a,void* b){ if(F(&g1) && (G(&g1)[0x18]&4)) H(a,b); }
