struct O { char p[12]; int id; };
extern void* G;
O* acq(void*, int, int);
void rel(void*, O**);
#pragma code_seg(".text$zz")
struct H { O* o; __forceinline H(O* x){ o=x; } __forceinline ~H(){ O* t=o; rel(G,&t); } };
#pragma code_seg()
int f(void* a, int id){
  O* o = acq(G,id,0);
  H h(o);
  return o->id;
}
