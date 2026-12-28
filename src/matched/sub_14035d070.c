typedef struct { unsigned int a, b; } P;
extern void *g1;
extern char *F(void);
extern unsigned int G(void);
void f(void *x, float t) { if (g1) { char *p = F(); if (p) { P *q = (P *)(p + 0xd988); q->a = G() + (unsigned int)(t * 1234.5f); q->b = q->a + 0x78; } } }
