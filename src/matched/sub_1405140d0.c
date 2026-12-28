typedef unsigned char u8;
struct E { void (*f)(u8, void *); void *x; };
extern struct E G_14105d8b8[];
struct S { char p[0x470]; int i; };
void sub_1405140d0(struct S *s, u8 c, void *p) { int i = s->i; if (i != -1) G_14105d8b8[i].f(c, p); }
