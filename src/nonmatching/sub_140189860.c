struct B { __int64 d[2]; ~B(); char *sub_14017dce0(); };
struct T { virtual void v0(); virtual void v1(); virtual int size(); };
struct D { char pad[0x18]; char *f18; char p1[0x10]; unsigned int flags; char p2[4]; T *t; char p3[0x10]; int f50; B name(); };
struct O { char p0[8]; T *f8; int f10; char p1[4]; char *f18; char p2[0x10]; int flags; char p3[0xc]; int f40; char p4[4]; int f48; char p5[4]; int f50; char p6[0x28]; char name[0x40]; };
extern "C" void sub_140189920(O *, D *);
extern "C" void sub_14010fb00(char *, const char *, int);
extern "C" void sub_140189860(O *o, D *d)
{
    sub_140189920(o, d);
    sub_14010fb00(o->name, d->name().sub_14017dce0(), 0x40);
    o->f8 = d->t;
    o->f50 = d->f50;
    o->flags = 1;
    o->flags = (d->flags & 0x100) | o->flags;
    o->flags = (d->flags & 0x200) ? (o->flags | 0x200) : o->flags;
    int n = o->f8->size();
    o->f10 = n;
    o->f48 = -1;
    o->f40 = -1;
    if (d->f18)
        o->f18 = d->f18 + n;
}
