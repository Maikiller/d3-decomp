typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct V4{ float a,b,c,d; }; struct V2{ float x,y; };
typedef void (*FN)(void*,V4*);
X void sub_1401f9ed0(char*,V2*,int); X float sub_140eac2e0(V4*); X void sub_1401f8470(char*); X void sub_1401fb940(char*); X void sub_1401fb070(char*); X void sub_1401fdce0(char*);
X void sub_1401fc920(char* o){
  if(F(int,o,0xc44)){
    V4 v;
    F(u32,o,0xc58)&=~2u;
    F(int,o,0xc40)=F(int,o,0xc3c);
    ((FN)F(void**,o,0)[0x130/8])(o,&v);
    V2 w; sub_1401f9ed0(o,&w,0);
    float a=sub_140eac2e0(&v);
    if(w.x>a){ F(u32,o,0xc58)|=2; F(int,o,0xc40)=F(int,o,0xc44); }
  }
  sub_1401f8470(o);
  sub_1401fb940(o);
  if(F(u32,o,0xc58)&0xc00) sub_1401fb070(o);
  sub_1401fdce0(o);
}
