typedef struct O O;
typedef struct { void* q; unsigned long (*AddRef)(O*); } VT;
struct O { VT* vt; };
typedef struct { char p0[0x18]; O* a; char p1[0x10]; O* b; O* c; } D;
typedef struct { int x, v; char p[0x10]; O* a; char p1[0x10]; O* b; O* c; } R;
typedef struct { char p[0xd8]; D* d; } T;
void* sub_1401757a0(int, int, int, int);
int sub_14038d880(T* t, R** out, int x, int y, int z, int w)
{
    R* r = (R*)sub_1401757a0(0x50, 4, 0, 1);
    r->v = w;
    r->a = t->d->a;
    r->c = t->d->c;
    r->b = t->d->b;
    r->a->vt->AddRef(r->a);
    r->c->vt->AddRef(r->c);
    r->b->vt->AddRef(r->b);
    *out = r;
    return 1;
}
