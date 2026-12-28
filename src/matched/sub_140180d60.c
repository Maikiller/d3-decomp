typedef struct { char pad[0x28]; unsigned __int64 a28, a30; unsigned int a38; int a3c; unsigned __int64 a40; } S;
extern int f(unsigned __int64);
#define mn(a,b) ((a) < (b) ? (a) : (b))
int s(S *t, unsigned __int64 n) {
    unsigned int x;
    if (!n) return 0;
    if (n <= t->a28) return 1;
    if (n < t->a40) return f(n) + (1 - t->a3c);
    x = (unsigned int)((n - t->a40) / t->a30) + t->a38;
    return mn(x, 30U) + 1;
}
