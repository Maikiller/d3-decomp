struct S{void*a;char*b;char*c;void*d;};
struct R{char*b;char*c;}; struct W{void*a;R r;void*d;};
extern "C" void sub_140dc2f70(W*s,char*p,int n){ R r={p,p+n}; s->a=0; s->d=0; s->r=r; }
