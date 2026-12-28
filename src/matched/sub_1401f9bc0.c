struct S { char p[0xa60]; char t[0x60]; int v; };
int sub_14019f6b0(void *);
int sub_1401f9bc0(struct S *s) { int r = sub_14019f6b0(s->t); if (!r) return r; return s->v; }
