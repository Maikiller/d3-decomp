// flags: /O2 /TP /GS-
struct S{ void* p; char a[0x20]; char b[1]; }; extern "C" void g(void*,void*,bool,int,void*);
extern "C" void sub_140636080(S* s,int* x){ g(s->p,(char*)s+0x28,true,*x,(char*)s+8); }
