extern int F(void);
extern char *g1;
extern char *g2;
void f(void) { if (F() && g1) *(int *)(g1 + 0x62f14) = *(int *)(g2 + 0x20); }
