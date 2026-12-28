struct O;
struct V{void* a; void* b; void* c; int (*f)(void*, struct O*, void*, void*);};
struct O{struct V* v;};
int sub_140c496a0(void* a, struct O* b, void* c, void* d){ if(!d) return 0; if(!b) return 0x17; return b->v->f(a, b, c, d); }
