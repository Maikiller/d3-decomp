typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X void* g_1416c6560; X void* sub_1406fe1c0(void*,int,int); X void sub_1406ff870(void*,void**);
struct __declspec(code_seg("hlp")) G{ void *h; __forceinline G(void*x):h(x){} __forceinline ~G(){ void *t=h; sub_1406ff870(g_1416c6560,&t);} };
struct O{ int id; int k; float f; };
X float sub_1401f4a70(O*); X char* sub_1404f7580(void*,int); X int sub_1401c4820(float); X float sub_1401e2ca0();
X float sub_1401f49a0(O* o, int n){
  if(n<=0) return 0.0f;
  float r=sub_1401f4a70(o)*(float)n;
  {
    G g(sub_1406fe1c0(g_1416c6560,o->id,0));
    char* t=sub_1404f7580(g.h,o->k);
    if(!t) r=0.0f;
    else r-=(float)sub_1401c4820((float)F(int,t,0x24)*0.015625f)*o->f/sub_1401e2ca0();
  }
  return r;
}
