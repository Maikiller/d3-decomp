struct C { char p[0x28]; int a; int pad; int b; };
struct W; struct VT { char p[0xf8]; void (*f)(struct W*); };
struct W { struct VT* vt; };
struct O { char p[0x28]; struct W* w; char q[0x120]; struct C* c; char r[0xc]; int z; };
int sub_1406ed110(struct O*);
void sub_1404a1090(struct O* o){ if(!sub_1406ed110(o)){ struct C* c=o->c; if(c && (c->b==0 || c->a<0xca)) o->z=0; o->w->vt->f(o->w);} }
