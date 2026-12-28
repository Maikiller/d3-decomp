struct O { char p[0x10]; int type; char q[0x4c]; void* e; };
extern void* G;
O* acq(void*, int, int);
void rel(void*, O**);
int q(void*, int);
#pragma code_seg(".text$zz")
struct H { O* o; __forceinline H(O* x){ o=x; } __forceinline ~H(){ O* t=o; rel(G,&t); } };
#pragma code_seg()
int f(void* u, char* a){
  if (q(*(void**)(a+0xb0), 0x80600)) return 1;
  int r;
  H h(acq(G, *(int*)(a+0xa4), 0));
  switch (h.o->type) {
  case 3: case 5: case 6: case 8: r = 1; break;
  case 9: r = q(h.o->e, 0x100d0) == -1; break;
  default: r = 0;
  }
  return r;
}
