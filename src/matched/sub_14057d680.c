extern void Z(void);
#pragma code_seg(push, "xx")
__declspec(noinline) static int F(char* a, char* b, float* r){ Z(); *r=1.0f; return 1; }
#pragma code_seg(pop)
extern void G(float, void*);
void f(char* a, char* b, void* c){ float t; if(F(a+0x10,b+0x14,&t)) G(t,c); }
