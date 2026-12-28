typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
X float g_141860990; X float g_141860994; X char* sub_1401983c0(void*); X float sub_140eabfa0(const float*); X float sub_140eac2e0(const float*);
X void sub_1401f05f0(char* o, float* o1, float* o2, const float* v){
  float x=g_141860990, y=g_141860994;
  Str* s=(Str*)(o+0x238);
  if(s->p!=sub_1401ba3b0()->p){ char* w=sub_1401983c0(s); x=F(float,w,0x4ec); y=F(float,w,0x4f0); }
  o1[1]=v[1]-y; o1[0]=v[0]-x;
  float a=sub_140eabfa0(v);
  float b=sub_140eac2e0(v);
  o2[1]=a; o2[0]=b;
}
