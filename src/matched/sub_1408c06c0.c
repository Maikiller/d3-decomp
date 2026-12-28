typedef struct { char p[0x10]; char *end; char *cur; } Rd;
extern void sub_14018a0d0(Rd *, unsigned, __int64);
typedef struct { char p[0x18]; unsigned n; } O;
typedef struct { char p[0xc]; unsigned v; } V;
int sub_1408c06c0(O *a, Rd *r, V *c)
{
    unsigned n = a->n;
    if (r->cur + n > r->end) return 0;
    sub_14018a0d0(r, c->v, n);
    return 1;
}
