extern __declspec(noalias) int F(char *, char *, float *);
extern void G(float, void *);
void f(char *a, char *b, void *c) { float o; if (F(a + 0x10, b + 0x14, &o)) G(o, c); }
