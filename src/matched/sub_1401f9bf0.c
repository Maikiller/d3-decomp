typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Sx{ u32 a; int b; float c; float d; int e; int f; float g; };
struct V4{ float x,y,z,w; };
typedef void (*FN)(void*,V4*);
X int g_141497234; X float sub_1401f4a70(Sx*); X float sub_140eabfa0(V4*);
X int sub_1401f9bf0(char* o){
  Sx s; s.a=F(u32,o,0xc38); s.b=F(int,o,0xc40)+g_141497234; s.c=1.0f; s.d=F(float,o,0xc50); s.e=1; s.f=1; s.g=1.0f;
  float h=sub_1401f4a70(&s);
  if(!(h>0.0f)) return 0;
  float q;
  { V4 v; ((FN)F(void**,o,0)[0x130/8])(o,&v); q=sub_140eabfa0(&v)/h; }
  V4 t={q,0,0,0};
  int n=(int)t.x;
  return n>1?n:1;
}
