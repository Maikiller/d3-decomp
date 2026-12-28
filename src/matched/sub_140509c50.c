struct E { char p[0x218]; }; struct T { char p[0x470]; struct E *a; };
struct T *sub_140509ee0(void *); void sub_140197ef0(struct E *);
void sub_140509c50(void *s, int i) { sub_140197ef0(sub_140509ee0(s)->a + i); }
