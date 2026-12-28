typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
extern void *g_1416c94a0; void *sub_1406fe1c0(void*,int,int); int sub_140567960(void*,void*); extern "C" void sub_1406ff870(void*,void**);
struct __declspec(code_seg("hlp")) G{ void *h; __forceinline G(void*x):h(x){} __forceinline ~G(){ void *t=h; sub_1406ff870(g_1416c94a0,&t);} };
int sub_1405679d0(int a, void *b){ G g(sub_1406fe1c0(g_1416c94a0,a,0)); return sub_140567960(g.h,b); }
