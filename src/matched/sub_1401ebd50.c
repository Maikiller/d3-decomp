typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Cb{ char pad[0x20]; void (*fn)(void*); };
typedef char* (*FN)(void*);
X u64 strlen(const char*);
#pragma intrinsic(strlen)
X char g_14166ee98; X void sub_140297c40(void*,void*,const char*,int,int,int);
X void sub_1401ebd50(char* o){
  float a=F(float,o,0x5dc);
  F(int,o,0x5e4)=1;
  if(a!=0.0f && a>=F(float,o,0x5e0)) return;
  Cb* c=F(Cb*,o,0x538);
  if(c && c->fn){ c->fn(o+0x30); return; }
  char* s=((FN)F(void**,o,0)[0x100/8])(o);
  if(s && (int)strlen(s)) sub_140297c40(&g_14166ee98,o+0x30,s,F(int,o,0x5c0),0,1);
}
