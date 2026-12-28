struct P{int F();}; struct C{void Rel();};
#pragma code_seg(".aux")
struct SP{C*c; __forceinline ~SP(){if(c) c->Rel();}};
struct R{P*p; SP s;};
#pragma code_seg()
R G(void*);
int f(void*x){R r=G(x); return r.p? r.p->F() : -1;}
