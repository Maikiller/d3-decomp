extern char D[];
extern void G(void *, int, int, int, void *);
void f(int a, int b, int c, void *d) { G(D, a, b, c, d); }
