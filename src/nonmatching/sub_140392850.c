void g(void*);
typedef int (*vf)(void*);
struct Sl { char p0[0x2e0]; char g[0x808-0x2e0]; unsigned char fl; char p1[0x30a0-0x809]; };
struct C { Sl a[1]; };
void f(C* c, int a1, int b){
  int i = (*(vf**)c)[0x330/8](c);
  Sl* a = c->a;
  g(a[i].g);
  unsigned char v = a1 ? 7 : 0;
  unsigned char w = v; w |= 8;
  a[i].fl = !b ? v : w;
}
