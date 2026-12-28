struct G_{ char p[0xa20]; void*q; };
extern G_*g1; extern int g2,g3;
struct R{ char p[0x88]; int v; };
R* F(void*, int);
int f(char*o){
  int id=*(int*)(o+0x1d8);
  if(id!=-1){ void*q=g1->q; if(q){ if(id==g2) id=g3; R*r=F(q,id); if(r) return r->v; } }
  return -1;
}
