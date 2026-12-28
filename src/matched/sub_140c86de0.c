struct E{char f; char p[0x6f];};
struct A{char p0[0x11044]; struct E e[7]; char p1[4]; int n;};
struct B{char p0[0x11044]; struct E e[1]; char p1[0x2a4]; int n;};
unsigned char sub_140c86de0(struct B* s){ int i; for(i = 0; i < s->n; i++) if(s->e[i].f) return 1; return 0; }
