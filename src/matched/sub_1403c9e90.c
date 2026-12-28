extern int F(void);
extern char* g1;
extern void G(void*);
void f(void){ if(F()) G(g1+0xd0); }
