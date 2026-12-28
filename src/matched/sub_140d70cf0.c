struct S{char p0[0xc]; int base;};
extern int sub_140d70ca0(struct S*, int);
int sub_140d70cf0(struct S* s, int i){ if(i < 0) return 0x55; return sub_140d70ca0(s, i + s->base); }
