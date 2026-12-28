extern char *F(void);
typedef void (*FN)(void *, void *);
void f(char *a) { void *o = *(void **)(*(char **)(F() + 0x20) + 0x28); (*(FN **)o)[0xb0 / 8](o, a + 0xb148); }
