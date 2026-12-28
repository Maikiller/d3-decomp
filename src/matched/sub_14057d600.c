extern __declspec(noalias) int F(char*,char*,float*);
extern void G(float,void*);
void f(char* a,char* b,void* c){ float t; if(F(a+0x10,b+0x14,&t)) G(t,c); }
