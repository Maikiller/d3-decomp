typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Cb{ char pad[0x28]; void (*fn)(void*); };
X void sub_14019c710(void*);
X void sub_1401ed2f0(char* o, char* ev){
  sub_14019c710(o+0x30);
  F(int,o,0x4d0)|=1;
  F(void*,o,0x4b0)=F(void*,ev,0x18);
  float a=F(float,o,0x498), b=F(float,o,0x49c);
  Cb* c=F(Cb*,o,0x538);
  F(float,o,0x4bc)=a; F(float,o,0x4c0)=b;
  if(c && c->fn) c->fn(o+0x30);
}
