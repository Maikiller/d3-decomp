struct Obj;
typedef void *(*Fn)(Obj *, void *, void *, unsigned int);
struct VT { void *s[4]; Fn f; };
struct Obj { VT *vt; };
struct Q { char pad[0x90]; void *f90; };
struct C { char pad0[8]; char f8[0x40]; Q *q; char pad1[0x10]; void *f60; char pad2[0x40]; char fa8[8]; };
extern "C" unsigned int sub_140179020(void *, int);
extern "C" void sub_14017a120(C *c, Obj *o)
{
    if (o) {
        Fn f = o->vt->f;
        unsigned int v = sub_140179020(c->fa8, 5);
        Q *q = c->q;
        c->f60 = f(o, q->f90, c->f8, v);
    }
}
