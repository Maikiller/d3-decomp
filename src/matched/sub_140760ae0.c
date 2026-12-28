struct N{int id; char p[0x1c]; N*next;};
struct T{char p[0x4c]; int a[24]; int b[24];}; int g(N*,const int*,const int*,int); int f(N*n,T*t,int use){ return g(n,t->a,t->b,use);}
