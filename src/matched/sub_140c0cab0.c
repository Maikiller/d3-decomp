typedef struct{char p[0x10];char(*f)(void*,void*,void*);void*c;char q[0x70];void*e;}S;
char sub_140c0cab0(S*s,void*b){ if(!s->f) return 1; return s->f(s->c,b,s->e); }
