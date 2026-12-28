extern void *F(void);
extern void G(void *);
void f(void) { G(F()); }
