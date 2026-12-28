struct P { void *a; char b[1]; };
struct P *sub_1401ba3b0(void *); void sub_1401ba4e0(void *, void *, void *);
void *sub_1401e6650(void *s, void *o) { struct P *p = sub_1401ba3b0(s); sub_1401ba4e0(o, p->a, p->b); return o; }
