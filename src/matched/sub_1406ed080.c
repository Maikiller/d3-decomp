extern char *F(void);
inline int has(char *a) { char *q = *(char **)(*(char **)(a + 0x20) + 0x150); return q && *(int *)(q + 0x50); }
int f(void) { if (has(F())) return 1; return 0; }
