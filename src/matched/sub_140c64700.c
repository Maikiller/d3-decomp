struct A{char p0[8]; void* a; int n; char p1[0x18]; char f;};
unsigned char sub_140c64700(struct A* a){ if(a->f && a->a && !a->n) return 1; return 0; }
