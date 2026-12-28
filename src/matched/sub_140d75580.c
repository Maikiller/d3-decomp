typedef struct { int a, v, b; } E;
int f(E* e, int n, int x) { int best = 0x62, r = x, lo, i; for (i = 0; i < n; i++) { int c = e[i].v; int d = x - c; if (d < 0) d = -d; if (d < best) { best = d; r = c; } } lo = (r + 0x20) & ~0x3f; if (x >= r) { if (x < lo + 0x30) x = r; } else { if (x > lo - 0x30) x = r; } return x; }
