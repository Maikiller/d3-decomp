extern char *g1;
extern void F(void *);
extern void H(int);
extern void I(void);
void f(void) { if (g1) { F(g1 + 0x78); H(0); I(); } }
