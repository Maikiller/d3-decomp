typedef struct S S; typedef struct{char(*f)(S*);}VT; struct S{VT*vt;};
int sub_140d09840(S*s,char*o){ *o=s->vt->f(s); return 0; }
