struct S{char p0[8]; void* b; char p1[0x24]; int k; char p2[8]; void* c;};
extern int sub_140aed500(void*, void*, int);
int sub_140afbd20(struct S* s, int x){ if(s->k == -1) return 0; return sub_140aed500(s->c, s->b, x); }
