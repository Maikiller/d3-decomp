struct V { float x[8]; };
struct O { char p[12]; int id; };
extern void* G; extern char G2[];
O* acq(void*, int, int);
void rel(void*, O**);
float gf(void*, int);
void xf(void*, V*, void*);
void call5(void*, int, V*, float, void*);
#pragma code_seg(".text$zz")
struct H { O* o; __forceinline H(O* x){ o=x; } __forceinline ~H(){ O* t=o; rel(G,&t); } };
#pragma code_seg()
void f(void* self, char* o, void* out){
  float s = gf(*(void**)(o+0xb0), 0x80000);
  V v;
  xf(G2, &v, o+0x84);
  O* p = acq(G, *(int*)(o+0xa4), 0);
  H h(p);
  call5(self, p->id, &v, s, out);
}
