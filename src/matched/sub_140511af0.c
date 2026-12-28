typedef struct S S; struct V { char p[0x48]; void (*f)(S *, int); }; struct S { struct V *vt; char p[0xa58]; int m; };
void sub_140511af0(S *s) { s->vt->f(s, 0); s->m = -1; }
