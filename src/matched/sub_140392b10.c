void g(void*);
struct Sl { char p0[0x2e0]; char g[0x7a4-0x2e0]; int flag; char p1[0x30a0-0x7a8]; };
typedef int (*vf)(void*);
struct C { Sl a[1]; };
void f(C* c, int flag){
  int i = (*(vf**)c)[0x330/8](c);
  Sl* a = c->a;
  g(a[i].g);
  a[i].flag = flag != 0;
}
