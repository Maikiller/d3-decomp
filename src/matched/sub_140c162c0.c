// flags: /O2 /TP /GS-
extern "C" __declspec(dllimport) void g(void*,int,void**,int);
struct S{ void* h; };
extern "C" void* sub_140c162c0(S* p){ void* x; g(p->h,0,&x,1); return x; }
