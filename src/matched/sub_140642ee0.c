struct P; struct PV { char p[0x50]; int (*f)(struct P*); };
struct P { struct PV* vt; };
struct O; struct OV { char p[0x48]; int (*f)(struct O*, void*, int); };
struct O { struct OV* vt; struct P* p; };
int sub_140642da0(struct O*, void*, void*, char);
int sub_140642ee0(struct O* o, void* a, void* b){ if(!o->p->vt->f(o->p) && !o->vt->f(o,a,0)) return sub_140642da0(o,a,b,1); return 0; }
