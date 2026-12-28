struct X { char pad[0x104]; unsigned int ref; };
struct R; typedef void (*F)(R *, X *);
struct R { char **vt; };
struct N { X *x; void *p; N *next; };
extern "C" R *g_1414720c8;
extern "C" char *g_141470d80;
extern "C" void sub_1401b15e0(N **, N *);
extern "C" void sub_1401756f0(void *, void *);
struct O { char pad[0x20]; char *arr; };
extern "C" void sub_1401ab560(O *o, int i)
{
    X *x = *(X **)(o->arr + (__int64)i * 0x238 + 0x228);
    if (x && (x->ref += 0xffffffff) == 0) {
        R *r = g_1414720c8;
        if (r)
            (*(F *)((char *)r->vt + 0x408))(r, x);
        char *g = g_141470d80;
        if (g) {
            N **head = (N **)(g + 0x4650);
            N *n = *head;
            while (n && n->x != x)
                n = n->next;
            sub_1401b15e0(head, n);
        }
        sub_1401756f0(x, 0);
    }
}
