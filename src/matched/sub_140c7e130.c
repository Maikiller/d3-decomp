struct S{char p0[0x1b0]; int n; char p1[0x11444]; unsigned gen;};
int sub_140c7e130(struct S* s, int i, unsigned __int64* o){ if(o && i >= 0 && i < s->n){ *o = (unsigned)(((s->gen << 12) | (i & 0xfff)) << 17) | 0x1ffff; return 0; } return 0x1f; }
