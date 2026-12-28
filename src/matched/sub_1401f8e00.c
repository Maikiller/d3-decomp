typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct V4{ float a,b,c,d; };
typedef void (*FN)(void*,V4*);
X void sub_1401eb670(char*); X void* sub_1401eb900(char*); X void sub_1401f8eb0(char*,u8,void*,void*,V4*,int*); X void sub_1401f92d0(char*,u8,void*);
X void sub_1401f8e00(char* o, u8 a, void* b){
  if(F(float,o,0xa58)==1.0f) sub_1401eb670(o);
  if(F(u8,o,0xc58)&0x20){
    void* r=sub_1401eb900(o);
    V4 v; ((FN)F(void**,o,0)[0x130/8])(o,&v);
    sub_1401f8eb0(o,a,b,r,&v,0);
  }
  sub_1401f92d0(o,a,b);
}
