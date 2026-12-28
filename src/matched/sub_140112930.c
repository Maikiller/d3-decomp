__declspec(dllimport) void G(int,void*); int g1(void); void*g2(void); void g3(void*,void*);
int g1a(void*);
void f(void**p,void*q){G(g1a(p),q); if(p[1]&&q&&!g2()) g3(q,p[1]);}
