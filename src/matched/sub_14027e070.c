extern char g_a[], g_b[];
extern int check(void *);
struct O { struct VT *vt; char p[0x10]; unsigned char f; };
struct VT { void *s[9]; void (*m)(struct O *, int); };
extern struct O *get(void *);
extern void reset(void *);
int sub_14027e070(void) {
    struct O *o; int r;
    if (!check(g_a)) return 0;
    o = get(g_a);
    r = (o->f >> 2) & 1;
    o->vt->m(o, 0);
    reset(g_b);
    return r;
}
