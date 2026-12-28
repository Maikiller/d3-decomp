extern "C" __declspec(dllimport) void D(void*);
struct B; void F(struct B*, void*, int); extern "C" void G(int, char*);
#pragma code_seg(".aux")
struct A { char* p; char buf[0x108]; __forceinline A(){ p=buf; } __forceinline ~A(){ if(p!=buf) D(p); } };
struct B : A { __forceinline B(void* a){ F(this,a,3); } };
#pragma code_seg()
void f(void* u, void* a){ B b(a); G(0,b.p); }
