typedef struct S S; typedef struct{void*a; int(*f)(S*);}VT; struct S{VT*vt;char p[0x38];int x;};
int sub_140be0210(S*s){ return s->vt->f(s) - s->x; }
