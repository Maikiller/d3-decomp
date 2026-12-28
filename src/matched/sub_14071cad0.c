extern int g1,g2; struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct P{int a,b; __forceinline P(int a,int b):a(a),b(b){}}; struct T : D { P p; void*c,*d,*e,*f; __forceinline T():p(g1,g2),c(0),d(0),e(0),f(0){} };
#pragma code_seg()
void*f(void*t){ return new(t) T; } /* sub_14071cad0 */
