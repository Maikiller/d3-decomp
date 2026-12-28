extern char *F(int);
static __forceinline int same(const int *p, const int *q) { if (*p == *q) return 1; return 0; }
int f(int a, int b) { char *x = F(a); if (x) { char *y = F(b); if (y && same((int *)(y + 4), (int *)(x + 0xb318))) return 1; } return 0; }
