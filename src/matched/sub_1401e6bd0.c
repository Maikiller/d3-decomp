typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct Fl{ u8 b0:1; u8 b1:1; };
struct W{ virtual void v0(); };
typedef void (*FN)(void*); typedef void (*FN2)(void*,void*);
X const char** sub_140197c50(); X void sub_14019c710(Str*); X void* sub_140197da0(Str*);
X void sub_1401e6bd0(char* o, int st){
  if((st==1)==((Fl*)(o+0x18))->b1) return;
  if(st==0){ if(*sub_140197c50()==F(const char*,o,0x30)) sub_14019c710(sub_1401ba3b0()); }
  ((Fl*)(o+0x18))->b1 = (st==1);
  ((FN)F(void**,o,0)[0x50/8])(o);
  Str* s=(Str*)(o+0x238);
  if(s->p!=sub_1401ba3b0()->p){ void* t=sub_140197da0(s); ((FN2)F(void**,t,0)[0xc0/8])(t,o+0x30); }
}
