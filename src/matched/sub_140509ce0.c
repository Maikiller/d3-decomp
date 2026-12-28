typedef struct S S; struct V { char p[0x120]; int (*f)(S *); }; struct S { struct V *vt; char p[0x1160]; __int64 m; };
int sub_140509ce0(S *s) { __int64 v = s->m; return s->vt->f(s) - (int)v; }
