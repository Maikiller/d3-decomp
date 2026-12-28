extern char D[];
extern void F(void *, void *);
extern void *G(int);
extern void H(void *, int, void *, void *);
void f(void *a, int *b) { void *x; F(a, b); x = G(b[2]); H(D, b[3], a, x); }
