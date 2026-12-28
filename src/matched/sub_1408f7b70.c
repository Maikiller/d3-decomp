extern void* g1; extern void* g2;
void* F(void*,int,int); int G(void*,int); extern "C" void H(void*,void**);
#pragma code_seg(".aux")
struct S { void* p; __forceinline S(void* q):p(q){} __forceinline ~S(){ void* t=p; H(g2,&t); } };
#pragma code_seg()
int f(void* u, char* b){ S s(F(g1,*(int*)(b+0xa4),0)); if(G(*(void**)((char*)s.p+0x60),0x40100)) return 0; return 1; }
