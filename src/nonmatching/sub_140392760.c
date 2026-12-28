void g(void*);
struct Sl { char p0[0x2e0]; char g[0x378-0x2e0]; struct E { float v; char p[0x30]; } e[1]; char p1[0x30a0-0x378-0x34]; };
typedef int (*vf)(void*);
struct C { Sl a[1]; };
void f(C* c, unsigned int k, float x){
  int i = (*(vf**)c)[0x330/8](c);
  Sl* a = c->a;
  g(a[i].g);
  a[i].e[k].v = x;
}
