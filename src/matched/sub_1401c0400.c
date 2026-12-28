extern int F(void *a, void *b, void *c, void *d, int e, int g);
int f(void *a, void *b, void *c, void *d, int e) { return F(a, b, c, d, -1, e); }
