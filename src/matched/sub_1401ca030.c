extern char *F(void);
void f(int a) { *(int *)(F() + 0x120) = a; }
