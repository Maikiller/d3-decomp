struct Obj;
typedef void *(*Fn)(Obj *, void *, void *, unsigned __int64);
struct VT { void *s[5]; Fn f; };
struct Obj { VT *vt; };
struct Q { char pad[0x90]; void *f90; };
struct C { char pad0[8]; char f8[0x40]; Q *q; char pad1[0x10]; void *f60; char pad2[0x40]; char fa8[8]; };
extern "C" unsigned __int64 sub_140179050(void *, int);
extern "C" void sub_140179f80(C *c, Obj *o)
{
    if (o) {
        Fn f = o->vt->f;
        unsigned __int64 v = sub_140179050(c->fa8, 5);
        Q *q = c->q;
        c->f60 = f(o, q->f90, c->f8, v);
    }
}
