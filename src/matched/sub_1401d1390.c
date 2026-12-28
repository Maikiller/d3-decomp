typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X void* g_141798100; X void* sub_1406fe1c0(void*,int,int); X void sub_1406ff870(void*,void**);
struct __declspec(code_seg("hlp")) G{ char *h; __forceinline G(int id){ h=(char*)sub_1406fe1c0(g_141798100,id,0); } __forceinline ~G(){ void *t=h; sub_1406ff870(g_141798100,&t);} };
struct R{ char d[0x20]; };
X int sub_1401d2420(int); X void sub_1404f9a20(R*,void*,float,float,void*); X void sub_1401d12e0(int,R*,R*);
X void sub_1401d1390(int a, void* b, void* c){
  G g(sub_1401d2420(a));
  R r1; sub_1404f9a20(&r1,c,F(float,g.h,0x48),F(float,g.h,0x4c),b);
  R r2; sub_1404f9a20(&r2,c,F(float,g.h,0x48),F(float,g.h,0x4c)-F(float,g.h,0x50),b);
  sub_1401d12e0(a,&r1,&r2);
}
