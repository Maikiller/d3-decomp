typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct __declspec(align(4)) Rc{ float a,b,c,d; };
X const char* g_141482340; X void* sub_1401983c0(void*); X void sub_140eabfb0(Rc*,Rc*,Rc*);
X Rc* sub_1401eb900(char* o){
  int f=F(int,o,0x4d0);
  if(f&2) return (Rc*)(o+0x498);
  if(f&4) return (Rc*)(o+0xa34);
  Rc r=*(Rc*)(o+0x9f4);
  Str* s=(Str*)(o+0x238);
  if(s->p!=g_141482340 && s->p!=sub_1401ba3b0()->p) sub_140eabfb0(sub_1401eb900((char*)sub_1401983c0(s)),&r,&r);
  F(int,o,0x4d0)|=4;
  *(Rc*)(o+0xa34)=r;
  return (Rc*)(o+0xa34);
}
