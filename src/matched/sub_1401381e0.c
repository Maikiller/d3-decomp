struct X { void *a; void *p; X(void*); ~X(); };
bool a(void*,void*,void*);
bool g(void*,void*,void*);
int f(void *s, void *b, void *c){ if(!a(s,b,c)) return 1; X x(s); if(x.p && c && !g(x.p,b,c)) return 0; return 1; }
