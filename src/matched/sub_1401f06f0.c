typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Gs{ char pad[0x30]; float dt; };
X Gs* g_1416f5250; X void sub_14051d310(void*,int,float);
struct T{ float t; int f; };
X void sub_1401f06f0(char* o){
  sub_14051d310(o+0x4dc,F(int,o,0x4d8),g_1416f5250->dt);
  T* t=(T*)(o+0x5e0);
  if(t->f){ float v=g_1416f5250->dt+t->t; t->f=0; t->t=v; }
  else { *(u64*)t=0; }
}
