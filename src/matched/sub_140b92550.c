typedef void *(*fn_t)(void *);
struct S{char p0[0x48]; void *o; char p1[0x58]; fn_t f;};
void *sub_140b92550(struct S *p){ fn_t f=p->f; return f(p->o); }
