typedef struct O O; struct V { void *a, *b; void (*f)(O *, int); }; struct O { struct V *vt; };
O *sub_1404ef650(void);
void sub_1404ef680(int x) { O *o = sub_1404ef650(); o->vt->f(o, x); }
