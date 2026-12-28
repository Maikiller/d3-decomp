int H(void*); void R(void*);
#pragma code_seg(".x")
struct P{ void*a; void*b; __forceinline ~P(){ if(b) R(b);} };
#pragma code_seg()
P mk(void*);
int f(void*a){ P p=mk(a); return p.a? H(p.a) : -1; }
