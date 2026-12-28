struct C{char p0[8]; void* a; char p1[0x28]; unsigned __int64 b; unsigned __int64 c; char p2[0x10]; char d;};
struct B{char p[0x20]; struct C* c;};
struct A{char p[0x10]; struct B* b;};
unsigned char sub_140c56820(struct A* a){ struct C* c = a->b->c; if(c->a && (c->c > 0 || (c->b > 0 && !c->d))) return 1; return 0; }
