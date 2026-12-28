struct S{void* p; int n;};
extern int sub_140ad2430(void*, void*, int);
int sub_140b1efc0(void* a, struct S* b, void* c){ if(!b->p) return 0; return sub_140ad2430(c, b->p, b->n); }
