typedef struct S S; struct V { void *a; int (*f)(S *); }; struct S { struct V *vt; char p[0x10]; unsigned char fl; char q[0x17]; char d[1]; };
void *sub_1401ba3b0(void);
void *sub_1401e64a0(S *s) { if (s->vt->f(s) && (s->fl & 1)) return s->d; return sub_1401ba3b0(); }
