extern char *F(int *);
extern int H(int);
extern void K(int, int, int);
void f(int *a) { K(H(*(int *)(F(a) + 4)), *a, 0xc); }
