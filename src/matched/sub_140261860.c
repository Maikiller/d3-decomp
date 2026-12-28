extern char *F(void *);
void f(void *o, int a) { *(int *)(F(o) + 0x40) = a; }
