extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long g1;
extern void* F(void*, int);
extern int G(void*, int);
extern int H(void);
struct A { char pad[0x198]; void** p; };
int f(int id){
  if(id!=-1){
    A* a=**(A***)TlsGetValue(g1);
    if(a->p){
      void* o=F(*a->p, id);
      if(o){
        int v=G(o, -2835);
        if(v){ v-=H(); return v>0?v:0; }
      }
    }
  }
  return -1;
}
