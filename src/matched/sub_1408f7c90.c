extern void* g1; extern void* g2;
void* F(void*,int,int); int G(void*,int); extern "C" void H(void*,void**);
#pragma code_seg(".aux")
struct S { void* p; __forceinline S(void* q):p(q){} __forceinline ~S(){ void* t=p; H(g2,&t); } };
#pragma code_seg()
int f(void* u, char* b){ int n=*(int*)(b+0xa4); if(n!=-1){ S s(F(g1,n,0)); if(G(*(void**)((char*)s.p+0x60),0x100d0)!=-1) return 1; } return 0; }
