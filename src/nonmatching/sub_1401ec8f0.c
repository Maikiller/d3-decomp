typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X float fabsf(float);
#pragma intrinsic(fabsf)
typedef void (*FN)(void*);
X void sub_1401ec8f0(char* o, float* d){
  if(fabsf(d[0])>=1e-6f || fabsf(d[1])>=1e-6f){
    F(float,o,0x4fc)+=d[0];
    F(float,o,0x500)+=d[1];
    F(float,o,0xa14)+=d[0];
    F(float,o,0xa18)+=d[1];
    ((FN)F(void**,o,0)[0xa8/8])(o);
  }
}
