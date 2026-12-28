typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X void* g_1414726f0; X void* sub_1406fe1c0(void*,int,int); X void sub_1406ff870(void*,void**);
struct __declspec(code_seg("hlp")) G{ void *h; __forceinline G(int id){ h=sub_1406fe1c0(g_1414726f0,id,0); } __forceinline ~G(){ void *t=h; sub_1406ff870(g_1414726f0,&t);} };

X void* sub_1401b5880(void*,int,int,void*,void*,int);
X void* sub_1401b3880(int id, void* a, void* b, int c, int e){
  G g(id);
  return sub_1401b5880(g.h,-1,c,a,b,e);
}
