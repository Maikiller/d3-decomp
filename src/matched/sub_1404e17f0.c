struct R{char p[0x8c]; int v;}; struct M{R*F(int);}; struct X{char p[0xa20]; M*m;};
extern X*G; extern int g1,g2;
int f(char*p){int id=*(int*)(p+0x1d8); return G->m->F(id==g1?g2:id)->v;}
