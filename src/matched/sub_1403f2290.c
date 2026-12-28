extern char g1;
extern char *F(void *);
extern void G(void);
void f(void) { if (F(&g1)[0x18] & 4) G(); }
