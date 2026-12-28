struct O { char p[0x60]; void* e; };
extern void* G;
O* acq(void*, int, int);
void rel(void*, O**);
int q(void*, int);
#pragma code_seg(".text$zz")
struct H { O* o; __forceinline H(O* x){ o=x; } __forceinline ~H(){ O* t=o; rel(G,&t); } };
#pragma code_seg()
struct A { char p[0xa4]; int id; };
#pragma code_seg(".text$zz")
__forceinline bool isa1(int t){ switch (t) { case 2: case 4: case 12: case 20: case 33: return true; } return false; }
#pragma code_seg()
int f(void* u, A* a){
  int r;
  H h(acq(G, a->id, 0));
  int t = q(h.o->e, 0x10301);
  if (isa1(t) || (unsigned)(t - 66) <= 4) r = 1; else r = 0;
  return r;
}
