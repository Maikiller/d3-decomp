extern char *F(void);
void f(void *a, int v) { *(int *)(F() + 0xd694) = v; }
