// flags: /O2 /TP /GS-
struct S{ void* p; char a[0x20]; char b[1]; }; extern "C" void g(void*,void*,int,int,void*);
extern "C" void sub_140635fe0(S* s,int* x){ g(s->p,(char*)s+8,0,*x,(char*)s+0x28); }
