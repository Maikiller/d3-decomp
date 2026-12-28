extern void F(int, int);
extern char *G(void *);
extern char D[];
extern int g1, g2;
void f(void *a, int v) { char *p; F(0x10, 1); g1 = v; p = G(D); p[0x4ab] = -(g2 != 0); }
