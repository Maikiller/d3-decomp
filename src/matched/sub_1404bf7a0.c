extern int *F(int);
extern void G(int);
void f(char *a) { int *p = F(*(int *)(a + 0xc)); if (p) G(*p); }
