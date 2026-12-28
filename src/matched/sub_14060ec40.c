struct R { char p[8]; void (*del)(void*); long rc; };
void sub_140533600(void*);
long sub_140120230(long*);
void op_delete(void*);
struct Ptr { R* r; __forceinline void reset(){ if(r){ if(!sub_140120230(&r->rc)){ R* x=r; x->del((char*)x+0x18); op_delete(x);} r=0; } } };
struct O { char p[0x38]; int f38; char q[0xc34]; Ptr r; };
void sub_14060ec40(O* o){ sub_140533600(o); o->f38=0; o->r.reset(); }
