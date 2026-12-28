typedef struct I I; typedef struct{void*a; void(*f)(I*,int*);}VT; struct I{VT*vt;}; typedef struct{char p[0x10];I*i;}S;
void sub_140b9f330(S*s,int x){ if(s->i) s->i->vt->f(s->i,&x); }
