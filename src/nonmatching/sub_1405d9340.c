typedef unsigned __int64 size_t;
void* alloc(size_t);
inline void* operator new(size_t, void* p){ return p; }
#pragma code_seg(".text$zz")
struct E { virtual void v(); char p[0x20]; __forceinline E(){} };
void E::v(){}
struct Blk { char raw[0x80*0x28];
  __forceinline void* operator new(size_t n) noexcept { return alloc(n); }
  __forceinline Blk(){ E* q = (E*)raw; for (int i = 0; i < 0x80; i++) ::new((void*)&q[i]) E; } };
struct O { char p[0x18]; int n; Blk* a; void init(int); };
#pragma code_seg()
void O::init(int u){
  a = new Blk;
  n = 0;
}
