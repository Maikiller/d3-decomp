typedef struct I I;
typedef struct { void *p[6]; int (*f6)(I *); void *p7; unsigned __int64 (*f8)(I *, char *); } V;
struct I { V *v; };
typedef struct { char pad[0x18]; unsigned __int64 sz; } H;
typedef struct { char pad[0x58]; I *i; char pad2[8]; H *a68; } S;
unsigned __int64 s(S *t, H *p) {
    H *h;
    if (!p) return 0;
    if (t->i && t->i->v->f6(t->i)) return t->i->v->f8(t->i, (char *)p);
    h = p - 1;
    if (h == t->a68) return 0;
    return h->sz >> 1;
}
