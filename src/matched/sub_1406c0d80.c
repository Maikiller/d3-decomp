// flags: /O2 /TP /GS-
struct S{ void* p; char a[0x10]; char b[1]; }; extern "C" void g(void*,void*,void*,int,void*);
extern "C" void sub_1406c0d80(S* s,int n,void* z){ g(s->p,(char*)s+8,(char*)s+0x18,n,z); }
