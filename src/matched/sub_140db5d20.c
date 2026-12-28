typedef struct { int a, b, k; } S;
int f(const S *a, const S *b) { int x = a->k, y = b->k; if (x < y) return -1; return x > y; }
