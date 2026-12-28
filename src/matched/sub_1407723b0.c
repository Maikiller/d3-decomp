extern unsigned long g_tls;
extern __declspec(dllimport) void *TlsGetValue(unsigned long);
struct N { int id; char p[0x160]; int owner; int pad; int pad2; struct N *next; };
struct S { char p[0x30]; struct N *a; char q[0x418]; struct N *b; };
struct W { char p[0x1b8]; struct S *s; };
struct O { int id; };
extern struct O *lookup(int);
struct N *sub_1407723b0(int id, int who) {
    struct S *s = (**(struct W ***)TlsGetValue(g_tls))->s;
    struct N *n, *c;
    if (who != -1) {
        struct O *o = lookup(who);
        if (o) {
            n = s->b;
            while (n) { c = n; n = n->next; if (c->id == id && c->owner == o->id) return c; }
        }
    }
    n = s->a;
    while (n) { c = n; n = n->next; if (c->id == id) return c; }
    return 0;
}
