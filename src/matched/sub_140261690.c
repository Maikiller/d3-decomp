struct X { char p[0xc]; int v; };
struct Y { char p[0x198]; void *q; };
struct Z { char p[0x20]; struct Y *y; };
extern struct Z *get(void);
extern void fill(void *, struct X **, void *, void *);
extern int g_mode;
int sub_140261690(void) {
    struct Z *z = get();
    struct X *x; __int64 a, b;
    if (!z) return 0;
    fill(z->y->q, &x, &a, &b);
    return x->v != (g_mode == 0x12);
}
